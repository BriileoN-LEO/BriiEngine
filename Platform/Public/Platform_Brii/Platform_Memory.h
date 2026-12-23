#pragma once

#include "dataManager/dataTypes_brii.h"

namespace brii
{ 
 BT_u64 platform_QuerySystemVRAMFallbackBytes(const char* vendor);
 
 ///this class is activate 
 class GPU_MemoryMonitor
 {

 };

 ///this class is only for monitor memory
 class MemoryMonitor
 {
  private:
  GPU_MemoryMonitor gpu_memMonitor{};
  
  public:
 

 };

 ///this class is for manage Custom Allocators(Arenas, Pools, Stack Allocator per frame)
 class MemoryManager
 {

 };

}
