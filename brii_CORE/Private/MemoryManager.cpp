
#include "Public/MemoryManager.h"
#include "Public/Platform_Brii/Platform_Memory.h"

namespace brii
{
 MemoryMonitor* app_MemoryMonitor{ nullptr };
 MemoryManager* app_MemoryManager{ nullptr };

 bool init_GpuMemInfo(const char* vendor)
 {
   if(app_MemoryMonitor)
  {
   return app_MemoryMonitor->activate_GPUmemMonitor(vendor);
  }
  
  return false;
 }
}


namespace app_BriiEngine
{  
 void link_MemoryMonitorPlatform(void* memMonitor)
 {
  brii::MemoryMonitor* appMemMonitor = static_cast<brii::MemoryMonitor*>(memMonitor);
  brii::app_MemoryMonitor = appMemMonitor;
 }

 void link_MemoryManagerPlatform(void* memManager)
 {
  brii::MemoryManager* appMemManager = static_cast<brii::MemoryManager*>(memManager);
  brii::app_MemoryManager = appMemManager;
 }

}
