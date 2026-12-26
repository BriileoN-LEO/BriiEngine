#pragma once

#include "dataManager/dataTypes_brii.h"
#include "Public/Platform_Brii/Platform_FileSystem.h"

namespace brii
{
 
 bool activate_GPUmemMonitor(const char* vendor);
 
 ///this class is activate 
 struct GPU_MemoryMonitor
 {
  BT_StringID dir_MemInfo;
  fileSys::fileStream vramUsedInfo_f;
 };
 ///this class is only for monitor memory
 class MemoryMonitor
 {
  private:
  [[maybe_unused]] GPU_MemoryMonitor gpu_memMonitor; ///this could not be used if the graphics card are not Nvidia
  bool files_memMonitor_activate {false}; //to consult if theres not memMonitor activate, only use sysfs
   
  public:
  
  MemoryMonitor();
  ~MemoryMonitor();
  
  ///functions for vram monitor
  void insert_GPUmemMonitor(GPU_MemoryMonitor in_GPUmemMonitor);
  GPU_MemoryMonitor& get_GPUmemMonitor(); 
  BT_u64 get_TotalVRAM(); 
  BT_u64 get_CurrentUsedVRAM();
   
  
 };

 ///this class is for manage Custom Allocators(Arenas, Pools, Stack Allocator per frame)
 class MemoryManager
 {
  private:

  public:
   

 };

}

namespace app_BriiEngine
{  
 void link_MemoryMonitorPlatform(brii::MemoryMonitor* memMonitor);
 void link_MemoryManagerPlatform(brii::MemoryManager* memManager);

}
