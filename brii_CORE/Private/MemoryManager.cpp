
#include "Public/MemoryManager.h"
#include "Public/Platform_Brii/Platform_Memory.h"

namespace brii
{
 BT_u64 QuerySystemVRAMFallbackBytes(const char* vendor)
 {
  return platform_QuerySystemVRAMFallbackBytes(vendor);
 }
}
