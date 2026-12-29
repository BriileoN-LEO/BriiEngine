#pragma once 

#include "dataManager/dataTypes_brii.h"

//This file is used only for 

namespace brii
{
 bool init_GpuMemInfo(const char* vendor);  
} 

namespace app_BriiEngine
{  
 void link_MemoryMonitorPlatform(void* memMonitor);
 void link_MemoryManagerPlatform(void* memManager);
}
