/* SPDX-License-Identifier: GPL-3.0-or-later
 * Project-written from the loop-mode change path in 001d911c and the pending-list
 * search in 001c599c. This notifies an existing buffer; it does not append one.
 */
#include <preinclude.h>
#include <nw/snd/snd_Channel.h>

namespace nw { namespace snd { namespace internal { namespace driver {

extern "C" void func_001d49e8(Voice* voice, int index, const nn::snd::CTR::WaveBuffer* buffer)
{
    func_001c5994(voice->m_pHardwareChannel[index], buffer);
}

} } } } // namespace nw::snd::internal::driver
