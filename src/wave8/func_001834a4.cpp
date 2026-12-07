#include <preinclude.h>
#include <nw/ut/ut_FrameHeap.h>

namespace nw {
namespace ut {

void *FrameHeap::Destroy()
{
    Finalize();
    return this;
}

} // namespace ut
} // namespace nw
