/* SPDX-License-Identifier: GPL-3.0-only
 * NintendoWare4Ctr contributors; upstream include/nw/lyt/lyt_Types.h
 * https://github.com/ctrdecomp/NintendoWare4Ctr/tree/15ddb5632db5a6f0d2f46e3827fc78df468684bd
 * Modified: move the upstream default constructor out of line; retain every
 * field default and the original Set call. See THIRD_PARTY.md.
 */
#include <preinclude.h>
#include <nw/lyt/lyt_Types.h>

namespace nw { namespace lyt {

TevStage::TevStage()
{
    Set(TEVMODE_REPLACE, TEVMODE_REPLACE,
        TEVSRC_PRIMARY, TEVSRC_PRIMARY, TEVSRC_PRIMARY,
        TEVSRC_PRIMARY, TEVSRC_PRIMARY, TEVSRC_PRIMARY,
        TEVOPRGB_RGB, TEVOPRGB_RGB, TEVOPRGB_RGB,
        TEVOPALP_ALPHA, TEVOPALP_ALPHA, TEVOPALP_ALPHA,
        TEVSCALE_1, TEVSCALE_1, TEVKONSTSEL_K0, TEVKONSTSEL_K0,
        false, false);
}

} }
