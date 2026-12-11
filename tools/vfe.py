"""T3: direct ELF proof for one absent primary virtual destructor. No aggregate authorization."""
from __future__ import annotations

import copy
from dataclasses import replace
import struct

from elftools.elf.relocation import RelocationSection
from inplace import LinkError, R_ARM_ABS32, R_ARM_CALL, R_ARM_JUMP24, R_ARM_V4BX, deleting_destructor_class
from inplace import _arm_switch_effects


# The compiler's virtual-call records: one per function that makes a virtual call, and one per object for the
# virtual member-function-pointer constants it takes (`&C::f`), which no function owns.
CALL_RECORDS = ('.arm_vfe_vcallinfo', '.arm_vfe_global_vcallinfo')


def require(test, reason):
    if not test:
        raise LinkError('T3: ' + reason)


def u32(b, i):
    return struct.unpack_from('<I', b, i)[0]


def annotations(elf):
    """Compiler annotations are provenance and an independent extent cross-check, NOT a whole-program use graph."""
    secs = list(elf.iter_sections())
    headers = [s for s in secs if s.name == '.arm_vfe_header']
    if (len(headers) != 1 or headers[0]['sh_type'] != 'SHT_PROGBITS'
            or headers[0]['sh_flags'] or headers[0].data() != bytes(4)):
        return {}, set(), {i: None for i, s in enumerate(secs) if s.name.startswith(CALL_RECORDS)}
    symtab = elf.get_section_index('.symtab')
    rels = {}
    for r in secs:
        if isinstance(r, RelocationSection):
            rels.setdefault(r['sh_info'], []).append(r)
    tables = {}
    for i, s in enumerate(secs):
        if not s.name.startswith('.arm_vfe_vtableinfo'):
            continue
        name = s.name.removeprefix('.arm_vfe_vtableinfo')
        incoming = rels.get(i, [])
        if (s['sh_type'] != 'SHT_PROGBITS' or s['sh_flags'] != 0x200 or len(incoming) != 1
                or incoming[0].is_RELA() or incoming[0]['sh_link'] != symtab or s['sh_size'] != 56):
            continue
        # The observed primary single-base producer record. Unknown metadata versions are not
        # a licence to interpret an arbitrary offset as a passive reference to a type.
        words = struct.unpack('<14I', s.data())
        if words != (0, words[1], 2, 0, 1, 2, 0, 0, 0, 1, 0, 1, 2, 0):
            continue
        edges = list(incoming[0].iter_relocations())
        if (sorted(e['r_offset'] for e in edges) != [0, 12, 28, 40]
                or any(e['r_info_type'] != R_ARM_ABS32 for e in edges)):
            continue
        targets = {e['r_offset']: secs[symtab].get_symbol(e['r_info_sym']).name for e in edges}
        if (targets[0] == name and targets[12] == targets[40] == '_ZTI' + name[4:]
                and targets[28].startswith('_ZTI') and targets[28] != targets[12]
                and all(secs[symtab].get_symbol(e['r_info_sym'])['st_info']['type'] == 'STT_OBJECT'
                        and secs[symtab].get_symbol(e['r_info_sym'])['st_value'] == 0 for e in edges)):
            tables.setdefault(name, []).append((i, 4 * words[1], targets[28]))
    calls = {i: call_record(s, rels.get(i, []), secs, symtab) for i, s in enumerate(secs)
             if s.name.startswith(CALL_RECORDS)}
    if not tables:
        return {}, set(), calls
    nonalloc = set()
    table_infos = {i for entries in tables.values() for i, _, _ in entries}
    for i, incoming in rels.items():
        src = secs[i]
        if src['sh_flags'] & 2:
            continue
        data = src.data()
        fdes = {}
        if src.name == '.debug_frame':
            p, cies = 0, set()
            while p + 8 <= len(data):
                length, cie = struct.unpack_from('<II', data, p)
                if length < 4 or p + 4 + length > len(data):
                    break
                if cie == 0xffffffff:
                    cies.add(p)
                elif cie in cies and length >= 12:
                    fdes[p + 8] = u32(data, p + 12)
                p += 4 + length
        for r in incoming:
            table = secs[r['sh_link']]
            edges = list(r.iter_relocations())
            vcall = (src.name.startswith('.arm_vfe_vcallinfo') and src['sh_type'] == 'SHT_PROGBITS'
                     and src['sh_flags'] in (0, 0x200) and len(data) >= 16
                     and len(data) == 16 + 20 * u32(data, 12) and len(incoming) == 1
                     and sorted(e['r_offset'] for e in edges) == [0, *range(16, len(data), 20)]
                     and all(e['r_info_type'] == R_ARM_ABS32 for e in edges)
                     and any(not e['r_offset'] and src.name == '.arm_vfe_vcallinfo' +
                             table.get_symbol(e['r_info_sym']).name for e in edges))
            for e in edges:
                s, off = table.get_symbol(e['r_info_sym']), e['r_offset']
                role = ''
                if (not r.is_RELA() and r['sh_link'] == symtab and e['r_info_type'] == R_ARM_ABS32
                        and off % 4 == 0 and off <= len(data) - 4 and not u32(data, off)):
                    if i in table_infos and off in (12, 28, 40):
                        role = 'tableinfo'
                    elif vcall and off >= 16 and s.name.startswith('_ZTI'):
                        role = 'callinfo'
                    elif vcall and not off and s['st_info']['type'] == 'STT_SECTION':
                        role = 'callinfo_owner'
                    elif off in fdes and not s['st_value'] and s['st_info']['type'] == 'STT_SECTION':
                        role = 'debug_fde:' + str(fdes[off])
                nonalloc.add((s['st_shndx'], s.name, i, role))
    return tables, nonalloc, calls


def call_record(src, incoming, secs, symtab, typed=False):
    """(owner section index, ((type-info name, slot bitmap), ...)) of one virtual-call record, else None.

    The observed form (armcc 5.04) of a function's `.arm_vfe_vcallinfo` record: a zero 16-byte header whose
    last word counts the entries, then per virtually called type (zero type-info pointer, n, n bitmap words,
    0, 0). Bit k is virtual slot k counted from the address point (`delete p` sets slot 1, `p->~B()` slot 0).
    The one relocation section carries an ABS32 against the owning function's section symbol at 0 and one
    against the type at each entry. The object's `.arm_vfe_global_vcallinfo` record (the slots its virtual
    member-function-pointer constants name) has the same entries after a zero 12-byte header whose last word
    counts them, no owner relocation, and owner None: no function owns it, so it always stays.
    With `typed` (v23) every entry must relocate against a zero-value `_ZTI` STT_OBJECT symbol, else None.
    """
    data = src.data()
    owned = src.name != CALL_RECORDS[1]
    header = 16 if owned else 12
    if (src['sh_type'] != 'SHT_PROGBITS' or src['sh_flags'] not in (0, 0x200) or len(data) < header
            or any(data[:header - 4]) or len(incoming) != 1 or incoming[0].is_RELA() or incoming[0]['sh_link'] != symtab):
        return None
    entries, starts, pos = [], [0] if owned else [], header
    for _ in range(u32(data, header - 4)):
        n = u32(data, pos + 4) if pos + 16 <= len(data) else 0
        end = pos + 16 + 4 * n
        if not n or end > len(data) or u32(data, pos) or u32(data, end - 8) or u32(data, end - 4):
            return None
        starts.append(pos)
        entries.append((pos, sum(u32(data, pos + 8 + 4 * k) << 32 * k for k in range(n))))
        pos = end
    relocs = list(incoming[0].iter_relocations())
    edges = {e['r_offset']: e for e in relocs}
    if (pos != len(data) or len(edges) != len(relocs) or sorted(edges) != starts
            or any(e['r_info_type'] != R_ARM_ABS32 for e in relocs)):
        return None
    table = secs[symtab]
    targets = [table.get_symbol(edges[at]['r_info_sym']) for at, _ in entries]
    if typed and any(s['st_info']['type'] != 'STT_OBJECT' or not s.name.startswith('_ZTI') or s['st_value']
                     for s in targets):
        return None
    types = tuple((s.name, bits) for s, (_, bits) in zip(targets, entries))
    if not owned:
        return None, types
    owner = table.get_symbol(edges[0]['r_info_sym'])
    if (owner['st_info']['type'] != 'STT_SECTION' or src.name != '.arm_vfe_vcallinfo' + owner.name
            or not isinstance(owner['st_shndx'], int)):
        return None
    return owner['st_shndx'], types


def table_chains(s, incoming, symbols):
    """v23: (cells, chain, type-pointer offsets) of one `.arm_vfe_vtableinfo` record, else None.

    armcc 4.1 and 5.04 (all frozen profiles) emit, after a zero word relocated against the table, the number of
    table words and an entry count, one entry per class from the table's class up its single-base chain: the
    path from that ancestor down to the class, each type a zero word relocated against its `_ZTI` followed by
    (0, 1) when another type follows and by (1, 2, 0) at the class. The entries are exactly the suffixes of one
    chain, in any order (a class with no base has one entry of one type). `chain` runs from the root to the class.
    """
    name = s.name.removeprefix('.arm_vfe_vtableinfo')
    size = s['sh_size']
    if (s['sh_type'] != 'SHT_PROGBITS' or s['sh_flags'] != 0x200 or len(incoming) != 1 or incoming[0].is_RELA()
            or size % 4 or size < 28 or not name.startswith('_ZTV')):
        return None
    data = s.data()
    words = struct.unpack(f'<{size // 4}I', data)
    targets = {}
    for e in incoming[0].iter_relocations():
        sym = symbols.get_symbol(e['r_info_sym'])
        if (e['r_info_type'] != R_ARM_ABS32 or e['r_offset'] % 4 or e['r_offset'] in targets
                or sym['st_info']['type'] != 'STT_OBJECT' or sym['st_value']):
            return None
        targets[e['r_offset']] = sym.name
    if words[0] or targets.get(0) != name or not words[1] or not words[2]:
        return None
    entries, offsets, pos = [], [], 12
    for _ in range(words[2]):
        entry = []
        while True:
            if pos + 12 > size or words[pos // 4] or not targets.get(pos, '').startswith('_ZTI'):
                return None
            entry.append(targets[pos])
            offsets.append(pos)
            if words[pos // 4 + 1:pos // 4 + 3] == (0, 1):
                pos += 12
                continue
            if pos + 16 > size or words[pos // 4 + 1:pos // 4 + 4] != (1, 2, 0):
                return None
            pos += 16
            break
        entries.append(tuple(entry))
    chain = max(entries, key=len)
    if (pos != size or sorted(targets) != [0, *offsets] or chain[-1] != '_ZTI' + name[4:]
            or len(set(chain)) != len(chain) or sorted(entries, key=len) != [chain[k:] for k in range(len(chain) - 1, -1, -1)]):
        return None
    return 4 * words[1], chain, frozenset(offsets)


def annotations_v23(elf):
    """v23 view of the same annotations: every single-inheritance table form, typed call records, and the role of
    every non-allocated relocation whether or not the object has a table. v22 keeps `annotations` unchanged.

    tables: {table name: [(vtableinfo index, table bytes, immediate base `_ZTI` or None, type offsets, chain)]}
    calls: {record index: (owner section or None, ((type name, bitmap), ...)) or None}, decoded with `typed`
    nonalloc: {(target section, target name, source section, role)} with role 'tableinfo', 'callinfo' (a type of a
    function record), 'callinfo_owner', 'pmf' (a type of a member-pointer record), 'debug_fde:<FDE length>' or ''.
    Without the one recognized `.arm_vfe_header` no table or record is decoded (every record is None), and the
    census still classifies debug frames.
    """
    secs = list(elf.iter_sections())
    headers = [s for s in secs if s.name == '.arm_vfe_header']
    annotated = (len(headers) == 1 and headers[0]['sh_type'] == 'SHT_PROGBITS'
                 and not headers[0]['sh_flags'] and headers[0].data() == bytes(4))
    symtab = elf.get_section_index('.symtab')
    rels = {}
    for r in secs:
        if isinstance(r, RelocationSection):
            rels.setdefault(r['sh_info'], []).append(r)
    tables, roles = {}, {}
    for i, s in enumerate(secs):
        if annotated and s.name.startswith('.arm_vfe_vtableinfo'):
            incoming = rels.get(i, [])
            decoded = (table_chains(s, incoming, secs[symtab])
                       if all(r['sh_link'] == symtab for r in incoming) else None)
            if decoded is not None:
                cells, chain, offsets = decoded
                tables.setdefault(s.name.removeprefix('.arm_vfe_vtableinfo'), []).append(
                    (i, cells, chain[-2] if len(chain) > 1 else None, offsets, chain))
                roles.update({(i, off): 'tableinfo' for off in offsets})
    calls = {i: call_record(s, rels.get(i, []), secs, symtab, typed=True) if annotated else None
             for i, s in enumerate(secs) if s.name.startswith(CALL_RECORDS)}
    for i, record in calls.items():
        if record is None:
            continue
        owner, _ = record
        data = secs[i].data()
        header = 16 if owner is not None else 12
        pos = header
        for _ in range(u32(data, header - 4)):
            roles[i, pos] = 'callinfo' if owner is not None else 'pmf'
            pos += 16 + 4 * u32(data, pos + 4)
        if owner is not None:
            roles[i, 0] = 'callinfo_owner'
    nonalloc = set()
    for i, incoming in rels.items():
        src = secs[i]
        if src['sh_flags'] & 2:
            continue
        data = src.data()
        fdes = {}
        if src.name == '.debug_frame':
            p, cies = 0, set()
            while p + 8 <= len(data):
                length, cie = struct.unpack_from('<II', data, p)
                if length < 4 or p + 4 + length > len(data):
                    break
                if cie == 0xffffffff:
                    cies.add(p)
                elif cie in cies and length >= 12:
                    fdes[p + 8] = u32(data, p + 12)
                p += 4 + length
        for r in incoming:
            table = secs[r['sh_link']]
            for e in r.iter_relocations():
                s, off = table.get_symbol(e['r_info_sym']), e['r_offset']
                role = ''
                if (not r.is_RELA() and r['sh_link'] == symtab and e['r_info_type'] == R_ARM_ABS32
                        and off % 4 == 0 and off <= len(data) - 4 and not u32(data, off)):
                    if (i, off) in roles:
                        role = roles[i, off]
                    elif off in fdes and not s['st_value'] and s['st_info']['type'] == 'STT_SECTION':
                        role = 'debug_fde:' + str(fdes[off])
                nonalloc.add((s['st_shndx'], s.name, i, role))
    return {'tables': tables, 'nonalloc': nonalloc, 'calls': calls}


def ancestry(obj, name):
    """`_ZTI` names from a class up its single-base chain, and whether this object describes every link.

    A descriptor this object defines gives its base (class type: none; si_class: the third word's target).
    A base it does not define, or any other shape, leaves the further ancestry unknown.
    """
    defined = {s.name: s for s in obj.defined_globals() if s.kind == 'STT_OBJECT' and s.name.startswith('_ZTI')}
    names = []
    while name not in names:
        names.append(name)
        if name not in defined:
            return names, False
        edges = sorted(obj.sections[defined[name].shndx].relocs, key=lambda e: e.offset)
        if len(edges) != 3:
            return names, len(edges) == 2
        name = edges[2].symbol.name
    return names, False


def may_call(entries, chain, known, slots):
    """Does a call record (type-info name, slot bitmap) name one of `slots` of this class or an ancestor?

    Only a type on the class's `_ZTI` chain can reach its table; with an incomplete chain any type might.
    """
    return any((typ in chain or not known) and any(bits >> slot & 1 for slot in slots) for typ, bits in entries)


def absent(link, sec, retained):
    """Conservative overapproximation of EVERY aligned placement in the text image, not just function starts.
    Wildcard unresolved fields, including every CALL (covers inlining). A32 B to a bound ARM function
    can match the ordinary relocation OR branchnop at fallthrough. No fixed-byte fingerprint threshold.
    """
    text = link.image.layout.text
    # Text is the first file segment. Include every mapped executable page, even tail padding.
    data, end = link.image.code, text.mapped_size
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM, CS_GRP_JUMP, CS_GRP_CALL, arm
    extent=next((o for o,k in sec.mapping if k=='$d'),sec.size)
    md=Cs(CS_ARCH_ARM,CS_MODE_ARM); md.detail=True; fixed={}; decoded=0
    for ins in md.disasm(sec.data[:extent],0):
        decoded+=ins.size
        if (arm.ARM_REG_PC not in ins.regs_access()[0] and not ins.group(CS_GRP_JUMP) and not ins.group(CS_GRP_CALL)):
            fixed[ins.address]=u32(ins.bytes,0)
    require(extent>0 and decoded==extent, 'unknown alignment or undecodable function prefix')
    jumps = []
    seen = set()
    for r in sec.relocs:
        i = r.offset
        require(i%4==0 and 0<=i<=sec.size-4 and i not in seen, 'overlapping, partial or unaligned code relocation')
        seen.add(i)
        fixed.pop(i,None)
        word=u32(sec.data,i)
        require(r.type in (R_ARM_ABS32, R_ARM_CALL, R_ARM_JUMP24), 'unmodelled code relocation')
        target = link.resolver.lookup(r.symbol.name)
        witness = r.symbol is retained if not isinstance(retained, tuple) else any(r.symbol is s for s in retained)
        if (i < extent and r.type == R_ARM_JUMP24 and word == 0xeafffffe and witness
                and not r.symbol.value and target and not target.thumb and target.address in link.functions):
            jumps.append((i, target.address))
    if fixed:
        # A long fixed run dramatically reduces the number of placements that reach the Python checks.
        runs = []
        for i in sorted(fixed):
            if runs and runs[-1][1] == i:
                runs[-1][1] += 4
            else:
                runs.append([i, i+4])
        a,b = max(runs, key=lambda p:p[1]-p[0])
        key = b''.join(struct.pack('<I', fixed[i]) for i in range(a,b,4))
        def possible():
            at = data.find(key, a, end)
            while at >= 0:
                p = at-a
                if (p+text.address)%4==0 and p+extent<=end: yield p
                at = data.find(key, at+1, end)
    else:
        def possible():
            yield from range((-text.address)%4,end-extent+1,4)
    for p in possible():
        if any(u32(data,p+i) != value for i,value in fixed.items()): continue
        if any(not (u32(data,p+i) == (0xea000000 | (((dest-(text.address+p+i+8))//4) & 0xffffff))
                       or dest == text.address+p+i+4 and u32(data,p+i) == 0xe1a00000) for i,dest in jumps): continue
        raise LinkError(f'T3: {sec.name} has a possible retained placement in executable text; no absence proof')
    return {'text_address':text.address, 'text_size':end, 'alignment':4, 'instruction_prefix':extent,
            'fixed_words':len(fixed), 'bound_tail_fields':len(jumps), 'possible_placements':0}


def writer(link, retained, row, table, ap, copies=False):
    """Prove a table+8 literal in $d reaches an offset-zero store through the entry receiver.

    With `copies` (v23) the receiver may also be a register an unconditional plain `MOV rN, rM` (LSL #0, no S)
    copied from it before either was written; any other write removes a register from the receiver set, and
    r0 itself may then be reused. Without it only r0, never written, is the receiver.
    """
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM, arm

    base = row['address']
    literals = {base + r.offset for r in retained.relocs
                if retained.mapping[-1][1] == '$d' and retained.mapping[-1][0] <= r.offset <= retained.size - 4
                and not r.offset % 4 and r.type == R_ARM_ABS32 and r.symbol.shndx == table.index
                and not r.symbol.value and link._addend(r, retained) == 8}
    allowed = (arm.ARM_INS_PUSH, arm.ARM_INS_MOV, arm.ARM_INS_LDR, arm.ARM_INS_LDRB,
               arm.ARM_INS_CMP, arm.ARM_INS_TST, arm.ARM_INS_STR)
    decoder = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    decoder.detail = True
    tracked = {}
    receivers = {0}  # A32 register numbers that still hold the entry r0
    for lo, hi in row['code_ranges']:
        if lo != base:
            continue
        for ins in decoder.disasm(link.image.read(lo, min(64, hi - lo)), lo):
            if ins.id not in allowed or ins.cc != arm.ARM_CC_AL:
                break
            effects = _arm_switch_effects(ins)
            if effects is None:
                break
            writes, _ = effects  # includes pre/post-index writeback, not just the load destination
            word = u32(ins.bytes, 0)
            reg = ins.operands[0].reg
            store_base = (word >> 16) & 15
            if (ins.id == arm.ARM_INS_STR and reg in tracked and
                    (word & 0xffff0fff == 0xe5800000 or word & 0xff7f0000 == 0xe4000000 if not copies else
                     store_base in receivers and (word & 0xfff00fff == 0xe5800000 or word & 0xff700000 == 0xe4000000))):
                load, literal = tracked[reg]
                return {'load': load, 'store': ins.address, 'literal': literal, 'receiver_offset': 0,
                        **({'receiver': f'r{store_base}'} if copies else {})}
            if arm.ARM_REG_PC in writes or not copies and arm.ARM_REG_R0 in writes:
                break
            for clobbered in writes:
                tracked.pop(clobbered, None)
            if copies:
                written = {n for n in range(13) if getattr(arm, f'ARM_REG_R{n}') in writes} | (
                    {13} if arm.ARM_REG_SP in writes else set()) | ({14} if arm.ARM_REG_LR in writes else set())
                copied = (word & 0xffff0ff0 == 0xe1a00000 and word & 15 in receivers  # mov rN, rM (LSL #0, no S)
                          and (word >> 12) & 15 < 13)
                receivers -= written
                if copied:
                    receivers.add((word >> 12) & 15)
                if not receivers:
                    break
            if ins.id == arm.ARM_INS_LDR and word & 0xff7f0000 == 0xe51f0000:
                offset = word & 4095
                literal = ins.address + 8 + (offset if word & (1 << 23) else -offset)
                if literal in literals and u32(link.image.read(literal, 4), 0) == ap:
                    tracked[reg] = ins.address, literal
        break
    raise LinkError('T3: retained destructor lacks supported literal-to-receiver vptr store')


def stage(link, obj, explicit):
    allocated = link._reference_sections(obj)
    tables = [s for s in obj.defined_globals() if s.kind=='STT_OBJECT' and s.name.startswith('_ZTV')]
    actions, changes, removed = [], {}, set()
    for vt in tables:
        bound = link.resolver.lookup(vt.name)
        if bound is None: continue
        table = obj.sections[vt.shndx]
        d0 = [r for r in table.relocs if deleting_destructor_class(r.symbol.name) and r.symbol.shndx in allocated]
        if not d0: continue
        # Do not narrow an existing v21 success unless T3 actually seeks to transform an emitted cell.
        base = bound.address
        ro = link.image.layout.rodata
        if base%4 or not ro.address <= base <= ro.address+ro.size-table.size: continue
        orig = link.image.read(base, table.size)
        if not any(r.offset%4==0 and 0<=r.offset<=len(orig)-4 and u32(orig,r.offset)==0 for r in table.relocs if r.offset>=8): continue
        require(not actions and not explicit and obj.origin is not None and obj.origin.kind=='object'
                and obj.combination_depth==0 and obj.input_origins==(obj.origin,), 'requires a single attested direct object/table and no explicit address overrides')
        obj.check_group_declarations()
        require(not obj.group_issues and not obj.symbol_table_issues and len(obj.section_origins)==obj.input_section_count
                and all(origin is obj.origin for origin in obj.section_origins.values())
                and all(obj.symbol_origins.get(id(s)) is obj.origin for s in obj.symbols), 'incomplete direct-object provenance')
        def unique(owner, kind, expected):
            sec = obj.sections[owner.shndx]; symbols = [s for s in obj.symbols if s.shndx==sec.index]
            globals_ = [s for s in symbols if s.name in expected and s.kind==kind and s.value==0
                        and s.bind in ('STB_WEAK','STB_GLOBAL') and s.visibility in ('STV_DEFAULT','STV_HIDDEN')]
            require(owner in globals_ and len(globals_)==len({s.name for s in globals_}), 'independent symbol or alias')
            require(all(s in globals_ or (s.bind=='STB_LOCAL' and (s.kind=='STT_SECTION' and s.name in ('', sec.name) and not s.value and s.size in (0,sec.size)
                        or s.kind=='STT_NOTYPE' and not s.size and (s.value,s.name) in sec.mapping)) for s in symbols), 'unrecognized section alias')
            require(not sec.nobits and len(sec.data)==sec.size and sec.elf_type=='SHT_PROGBITS' and not sec.writable
                    and not sec.link_order and not sec.entsize and sec.index not in link._retained_sections, 'rooted or unmodelled section')
            link._section_metadata_identity(obj,sec)
            require(sec.metadata.flags == 2 + 4*int(sec.executable) + 512*int(bool(sec.comdat)) and not sec.metadata.address
                    and not sec.metadata.link and not sec.metadata.info and sec.align>0 and sec.align&(sec.align-1)==0, 'unsupported section flags or metadata')
            if kind == 'STT_OBJECT':
                require(not sec.executable and owner.size == sec.size, 'object does not own entire section')
            else:
                require(sec.executable and sec.name == 'i.' + owner.name and sec.align >= 4
                        and sec.mapping in ([(0, '$a')], [(0, '$a'), (owner.size, '$d')])
                        and 0 < owner.size <= sec.size and (owner.size == sec.size or len(sec.mapping) == 2)
                        and all(s is owner or not s.size for s in globals_),
                        'not a sole A32 function with exact instruction extent and same-entry aliases')
                link._check_destructor_mapping(sec, symbols)
            return sec, globals_
        unique(vt,'STT_OBJECT',{vt.name})
        v23_tables = link.model.vtable_chain_annotations
        anns=(obj.vfe23['tables'] if v23_tables else getattr(obj,'vfe_tables',{})).get(vt.name,[])
        gs=[g for g in obj.group_declarations if g.signature==vt.name]
        require(len(anns)==len(gs)==1 and anns[0][1]==table.size and set(gs[0].members)=={anns[0][0],table.index}
                and table.comdat==vt.name and table.name=='.constdata_'+vt.name and table.align==4 and table.size%4==0,
                'missing exact compiler table annotation/extent/COMDAT identity')
        calls=obj.vfe23['calls'] if link.model.typed_call_records else getattr(obj,'vfe_calls',{})
        require(None not in calls.values(), 'unsupported virtual-call annotation record')
        require(not any(table.data) and not u32(orig,0), 'not a primary table of zero-addend pointer cells (secondary groups unsupported)')
        edges={r.offset:r for r in table.relocs}
        require(len(edges)==len(table.relocs) and set(edges)==set(range(4,table.size,4)) and all(r.type==R_ARM_ABS32 and r.symbol.value==0 for r in edges.values()), 'missing, extra or non-entry table relocation')
        encoded=deleting_destructor_class(d0[0].symbol.name); cls=vt.name[4:]; expected_cls=encoded if not cls.startswith('N') else 'N'+encoded+'E'
        j=d0[0].offset; d1='_ZN'+encoded+'D1Ev'; d2='_ZN'+encoded+'D2Ev'
        complete=edges.get(j-4) and edges[j-4].symbol
        # v23: armcc 4.1 names the complete-object cell by D2, an exact alias of D1 at offset 0 of one section.
        alias_cell=(link.model.alias_destructor_cells and bool(complete) and complete.name==d2 and isinstance(complete.shndx,int)
                    and any(s.name==d1 and s.shndx==complete.shndx and s.value==0 and s.kind=='STT_FUNC' for s in obj.symbols))
        require(cls==expected_cls and len(d0)==1 and j>=12 and (edges[j-4].symbol.name==d1 or alias_cell), 'wrong class or nonadjacent D1/D0 pair')
        a,b=(u32(orig,j-4),u32(orig,j)); require(bool(a)!=bool(b),'need one live and one absent destructor slot')
        keep=edges[j-4 if a else j].symbol; keep_addr=a or b
        require(keep.shndx in obj.sections and link.resolver.lookup(keep.name) and link.resolver.lookup(keep.name).address==keep_addr
                and keep_addr in link.functions and link.functions[keep_addr]['isa']=='arm' and link.functions[keep_addr]['kind']=='function', 'live destructor does not agree with its independently bound ordinary ARM entry')
        kept, kept_names = unique(keep, 'STT_FUNC', {keep.name, d2} if keep.name == d1 else {d1, d2} if alias_cell and keep.name == d2 else {keep.name})
        require(kept.mapping and kept.mapping[0] == (0, '$a') and kept.size == link.functions[keep_addr]['size'],
                'retained destructor is not a complete independent ARM section')
        # Check every surviving cell by its own binding, not by assigning it the address found there.
        nulls=[]
        for off in range(8,table.size,4):
            sym=edges[off].symbol; value=u32(orig,off); target=link.resolver.lookup(sym.name)
            if value:
                require(target and value==(target.address|int(target.thumb)) and target.address in link.resolver.call_targets,
                        f'live slot +{off:#x} has no agreeing independent binding: {sym.name}')
            else:
                require(sym.kind=='STT_FUNC' and sym.shndx in obj.sections and target is None, f'null slot +{off:#x} target {sym.name} is bound or not defined in this unit')
                nulls.append(off)
        require(len(nulls) == 1, 'additional unidentified null virtual slots are outside T3')
        install=writer(link,obj.sections[keep.shndx],link.functions[keep_addr],table,base+8,link.model.receiver_copies)
        deadcode={}; cells=set(nulls); rttis=set(); allowed=set(); named={r.get(k) for f in link.functions.values() for r in (f,*f.get('entries',[])) for k in ('symbol','name') if r.get(k)}
        for off in nulls:
            sym=edges[off].symbol; sec,aliases=unique(sym,'STT_FUNC',{sym.name,d2} if sym.name==d1 else {d1,d2} if alias_cell and sym.name==d2 else {sym.name})
            require(sec.index not in deadcode and all(link.resolver.lookup(s.name) is None and s.name not in named for s in aliases), 'target is shared, catalogued or address-bound')
            require(sec.size%4==0 and sec.align>=4 and sec.mapping and sec.mapping[0]==(0,'$a') and all(k in ('$a','$d') for _,k in sec.mapping), 'unsupported function mapping')
            proof = absent(link, sec, tuple(kept_names) if alias_cell else keep)  # v23: a B to either name is the entry
            deadcode[sec.index]={'action':'T3_vfe','section':sec.name,'size':sec.size,'section_index':sec.index,'symbols':[s.name for s in aliases],
                **link._object_provenance(obj,sec.index),'vtable':vt.name,'vtable_address':base,'table_section':table.index,'table_bytes':table.size,'slot_offset':off,'slot_index':(off-8)//4,
                'witness_section':keep.shndx,'witness_address':keep_addr,'witness_size':kept.size,'writer':install,'absence':proof}
            allowed.add((table.index,off,sec.index))
        def rtti(sym,seen):
            name=sym.name
            require(name.startswith(('_ZTS','_ZTI')) and sym.shndx in obj.sections and sym.shndx not in seen and not link.resolver.lookup(name), 'missing, bound, or cyclic RTTI closure')
            if sym.shndx in rttis: return
            sec,_=unique(sym,'STT_OBJECT',{name}); rttis.add(sec.index)
            gs=[g for g in obj.group_declarations if g.signature==name]; require(len(gs)==1 and gs[0].members==(sec.index,) and sec.comdat==name and sec.name=='.constdata_'+name,'nonexclusive RTTI COMDAT')
            if name.startswith('_ZTS'):
                require(not sec.relocs and sec.data==name[4:].encode()+b'\0' and sec.data not in link.image.code, 'RTTI name has original placement or unknown contents')
                return
            es=sorted(sec.relocs,key=lambda e:e.offset); size=sec.size
            require(size in (8,12) and sec.data==struct.pack('<I',8)+bytes(size-4) and [e.offset for e in es]==list(range(0,size,4)) and all(e.type==R_ARM_ABS32 for e in es),'unsupported RTTI shape (only class/si_class)')
            abi='_ZTVN10__cxxabiv1'+('17__class_type_infoE' if size==8 else '20__si_class_type_infoE')
            require(es[0].symbol.name==abi and es[0].symbol.shndx=='SHN_UNDEF' and es[0].symbol.value==0
                    and es[1].symbol.name=='_ZTS'+name[4:] and all(e.symbol.value==0 for e in es),
                    'RTTI ABI, addend or name mismatch')
            if name == '_ZTI' + cls:
                require(size == 8 if anns[0][2] is None else size == 12 and es[2].symbol.name == anns[0][2],
                        'VFE primary base-type annotation disagrees with RTTI descriptor')
            for e in es[1:]:
                require(e.offset!=8 or e.symbol.name.startswith('_ZTI'), 'RTTI base not typeinfo')
                allowed.add((sec.index,e.offset,e.symbol.shndx)); rtti(e.symbol,seen|{sec.index})
        typ=edges[4].symbol; require(typ.name=='_ZTI'+cls,'wrong header RTTI identity')
        if not u32(orig,4):
            rtti(typ,set()); allowed.add((table.index,4,typ.shndx)); cells.add(4)
        else: require(link.resolver.lookup(typ.name) and link.resolver.lookup(typ.name).address==u32(orig,4),'live RTTI is not independently bound')
        companions=link._removed_unwind_sections(obj,{},deadcode); dead=set(deadcode)|rttis|set(companions)
        require(not dead.intersection(link._retained_sections), 'retention root in removed closure')
        require(not any(s.name and link.resolver.lookup(s.name) for s in obj.symbols if s.shndx in dead),
                'bound alias in removed closure')
        # A retained function's call record is the compiler's statement that it may call a slot of that type.
        chain,known=ancestry(obj,'_ZTI'+cls)
        for owner,entries in calls.values():
            require(owner in dead or not may_call(entries,chain,known,[(off-8)//4 for off in nulls]),
                    'a retained virtual-call record may use the eliminated slot')
        dead_names={s.name for s in obj.symbols if s.shndx in dead and s.name}
        type_names={s.name for s in obj.defined_globals() if s.shndx in rttis and s.name.startswith('_ZTI')}
        for i,n,src,role in (obj.vfe23['nonalloc'] if v23_tables else obj.vfe_nonalloc_targets):
            if i in dead or n in dead_names:
                debug=role.startswith('debug_fde:') and i in deadcode and 0<int(role.split(':')[1])<=deadcode[i]['size']
                passive_type=n in type_names and (role=='callinfo' or role=='tableinfo' and src==anns[0][0])
                require(debug or passive_type or role=='callinfo_owner' and i in deadcode,
                        'nonallocated relocation is not a structural compiler type-info/call annotation or offset-zero debug FDE')
        # Validate ALL allocated sources, including zero-size dependency sections and the proposed dead sets.
        for src in allocated.values():
            for kind,index in link._section_dependency_edges(obj,src):
                if index in dead: require(kind=='link_order' and companions.get(src.index)==index,'another allocated header references the eliminated entity')
            for e in src.relocs:
                dest=e.symbol.shndx
                if dest not in dead: continue
                if src.index in companions: continue  # exact key, tail, personality and owner already vetted by v18
                require((src.index,e.offset,dest) in allowed, f'{src.name}+{e.offset:#x}: another allocated reference to {obj.sections[dest].name}')
        for idx in dead:
            sig=obj.sections[idx].comdat
            if sig:
                gs=[g for g in obj.group_declarations if g.signature==sig]
                require(len(gs) == 1 and set(gs[0].members) <= dead, 'incomplete affected COMDAT/copy closure')
        for entry in deadcode.values():
            entry['rtti_sections']=[{'index':i,'section':obj.sections[i].name,'size':obj.sections[i].size} for i in sorted(rttis)]
            entry['unwind_sections'] = [{'index': i, 'section': obj.sections[i].name,
                                         'size': obj.sections[i].size} for i in sorted(companions)]
            entry['zeroed_offsets']=sorted(cells)
        actions.extend(deadcode.values()); removed.update(dead)
        changes[table.index]=replace(table,relocs=[r for r in table.relocs if r.offset not in cells])
    if not actions: return obj, []
    projected=copy.copy(obj); projected.sections={i:changes.get(i,s) for i,s in obj.sections.items() if i not in removed}
    return projected, actions


def require_u2(test, reason):
    if not test:
        raise LinkError('U2: ' + reason)


def stage_unreferenced(link, obj, explicit):
    """U2 (v23): drop the unbound function sections nothing that stays can reach, each absent from the whole image.

    A function an object defines but no section of it that stays references, and that no binding names, is what
    armlink's unused-section elimination removes when no other input references it either (for example, a member
    the compiler expanded into every caller but still emitted). Every allocated section that is neither such a
    function nor an unwind table is a root; a root's relocations and header dependencies, and the unwind tables
    of a reached function, are followed. Each unreached function must be a sole, unrooted A32 section with no bound
    or catalogued name, its COMDAT group and own unwind entries must go with it, only structural non-allocated
    compiler records may name it, and no aligned placement of its body may exist anywhere in executable text.
    Composition later lets another input only veto. Returns (projected object, actions).
    """
    sections = link._reference_sections(obj)
    # R1 inlines every call that stays; a candidate-only callee that only removed code calls goes with that code.
    r1 = set(link._candidate_only_callees(obj, explicit))
    unbound = {}
    for fn in obj.defined_functions():
        if fn.name not in explicit and link.resolver.lookup(fn.name) is None:
            unbound.setdefault(fn.shndx, []).append(fn)
    if not set(unbound) - r1:
        return obj, []
    require_u2(not explicit and obj.origin is not None and obj.origin.kind == 'object' and obj.combination_depth == 0
               and obj.input_origins == (obj.origin,), 'requires a single attested direct object and no explicit address overrides')
    obj.check_group_declarations()
    require_u2(not obj.group_issues and not obj.symbol_table_issues and len(obj.section_origins) == obj.input_section_count
               and all(origin is obj.origin for origin in obj.section_origins.values())
               and all(obj.symbol_origins.get(id(s)) is obj.origin for s in obj.symbols), 'incomplete direct-object provenance')
    census = obj.vfe23['nonalloc']

    def unwind(section):
        return section.name.startswith(('.ARM.exidx', '.ARM.extab')) or section.elf_type == 'SHT_ARM_EXIDX'

    live, pending = set(), [i for i, s in sections.items() if i not in unbound and not unwind(s)]
    while pending:
        i = pending.pop()
        if i in live or i not in sections:
            continue
        live.add(i)
        targets = [e.symbol.shndx for e in sections[i].relocs if e.type != R_ARM_V4BX]
        targets += [index for _, index in link._section_dependency_edges(obj, sections[i])]
        targets += [j for j, s in sections.items() if unwind(s) and s.link_order and s.linked_section == i]
        pending.extend(t for t in targets if isinstance(t, int))
    if (set(unbound) - r1) & live:
        return obj, []  # a reached unbound function needs a binding: the ordinary error stands
    unbound = {index: functions for index, functions in unbound.items() if index not in live}
    named = {r.get(k) for f in link.functions.values() for r in (f, *f.get('entries', [])) for k in ('symbol', 'name') if r.get(k)}
    rows = {}
    for index, functions in sorted(unbound.items()):
        sec = obj.sections[index]
        symbols = [s for s in obj.symbols if s.shndx == index]
        owner = next((fn for fn in functions if fn.value == 0 and sec.name == 'i.' + fn.name), None)
        require_u2(owner is not None and all(fn.value == 0 and (fn is owner or not fn.size) for fn in functions),
                   'not a sole function section named for its entry')
        require_u2(all(s in functions or s.bind == 'STB_LOCAL' and (
                       s.kind == 'STT_SECTION' and s.name in ('', sec.name) and not s.value and s.size in (0, sec.size)
                       or s.kind == 'STT_NOTYPE' and not s.size and (s.value, s.name) in sec.mapping) for s in symbols),
                   'unrecognized symbol in the section')
        require_u2(not any(s.name and (s.name in explicit or link.resolver.lookup(s.name) or s.name in named) for s in symbols),
                   'a name in the section is bound or catalogued')
        require_u2(sec.executable and not sec.nobits and len(sec.data) == sec.size and sec.elf_type == 'SHT_PROGBITS'
                   and not sec.writable and not sec.link_order and not sec.entsize and sec.align >= 4
                   and sec.index not in link._retained_sections, 'rooted or unmodelled section')
        link._section_metadata_identity(obj, sec)
        require_u2(sec.metadata.flags == 6 + 512 * int(bool(sec.comdat)) and not sec.metadata.address
                   and not sec.metadata.link and not sec.metadata.info, 'unsupported section flags or metadata')
        require_u2(sec.mapping in ([(0, '$a')], [(0, '$a'), (owner.size, '$d')]) and 0 < owner.size <= sec.size
                   and (owner.size == sec.size or len(sec.mapping) == 2) and sec.size % 4 == 0,
                   'not a sole A32 function with exact instruction extent')
        link._check_destructor_mapping(sec, symbols)
        try:
            proof = absent(link, sec, None)
        except LinkError as error:
            raise LinkError('U2: ' + str(error).removeprefix('T3: ')) from None
        rows[index] = {'action': 'U2_unreferenced', 'section': sec.name, 'size': sec.size, 'section_index': index,
                       'symbols': sorted(s.name for s in functions), **link._object_provenance(obj, index),
                       'absence': proof}
    companions = link._removed_unwind_sections(obj, {}, rows)
    dead = set(rows) | set(companions)
    require_u2(not dead & set(link._retained_sections), 'retention root in the removed closure')
    for i in dead:
        sig = obj.sections[i].comdat
        if sig:
            gs = [g for g in obj.group_declarations if g.signature == sig]
            require_u2(len(gs) == 1 and set(gs[0].members) <= dead, 'incomplete affected COMDAT/copy closure')
    for src in sections.values():
        if src.index in dead:
            continue
        require_u2(not any(e.symbol.shndx in dead for e in src.relocs if e.type != R_ARM_V4BX)
                   and not any(index in dead for _, index in link._section_dependency_edges(obj, src)),
                   f'{src.name} still references the removed closure')
    dead_names = {s.name for s in obj.symbols if s.shndx in dead and s.name}
    for i, n, src, role in census:
        if i in dead or n in dead_names:
            debug = role.startswith('debug_fde:') and i in rows and 0 < int(role.split(':')[1]) <= rows[i]['size']
            require_u2(debug or role == 'callinfo_owner' and i in rows,
                       'a non-allocated relocation that is not an own debug frame or call record names a removed function')
    projected = copy.copy(obj)
    projected.sections = {i: s for i, s in obj.sections.items() if i not in dead}
    return projected, list(rows.values())
