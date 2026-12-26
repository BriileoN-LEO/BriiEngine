
#include "Public/MemoryManager.h"
#include "Public/Platform_Brii/Platform_Memory.h"

namespace brii
{
 bool init_GpuMemInfo(const char* vendor)
 {
  return activate_GPUmemMonitor(vendor);
 }
}
