
#include "Public/Platform_Brii/Platform_Memory.h"
#include "Localization/Public/LocStr_Calls.h"
#include <unistd.h>

namespace brii
{
 static MemoryManager* memoryManager_linkApp{ nullptr }; 
 static MemoryMonitor* memoryMonitor_linkApp{ nullptr };

 //Find the card0 prefix with the name correctly, it could be any number of card
 static bool drmCardFilter(const BT_String& name)
 { 
  if(name.str_len() > 5 || name.str_len() != 5 || name.compare(0, 4, "card") != 0)
  {
   return false;
  } 
 
  return std::isdigit(name[4]);
 }

 bool activate_GPUmemMonitor(const char* vendor)
 {
  //If theres no vendor
  //GET THE MEMORY VRAM of GPU
  fileSys::path dirPath {"/sys/class/drm"}; 

  BT_u64 bestBudgetBytes{};
   
 //If the directory path exists
  if(dirPath.status == fileSys::DirectoryPath)
  { 
   fileSys::directory dirIterate {dirPath};
   if(!dirIterate.is_valid())
    {
     return false; 
    } 
   
   for(const auto& entryDir : dirIterate)
   {
     //inspect if the file in the directory is named "card#" 
    const char* nameEntry {entryDir.name};
    if(!drmCardFilter(nameEntry))
    {
     continue;
    }
 
    BT_String pathDir_device { BT_String(dirPath.name) + "/" + BT_String(nameEntry) + BT_String("/device")};
   ////Vendor consult if is equal to the vendor in the file of the card
   if(vendor != nullptr)
    {
     BT_String pathDir_vendor = pathDir_device + "/vendor";
      
     fileSys::fileStream readVendor {pathDir_vendor, BF_Ios::o_readF, BF_Ios::op_standard};
      
     if(!readVendor.is_open())
     {
      continue;
     }
     
     char bufferRead[32];
     ssize_t bytesRead {};
     
     do
     {
      bytesRead = readVendor.pread_file(bufferRead, sizeof(bufferRead) - 1, 0); ///implement a better function for this pread 
     } while (bytesRead == -1 && errno == EINTR);
     
     readVendor.close_file();

    if(bytesRead <= 0)
    {
     continue;
    }
     
    while(true)
    {
     if(bytesRead > 0)
     {
      char& bR = bufferRead[bytesRead - 1];
      switch(bR)
      { 
       case ('\n') : bytesRead--;
       case ('\r') : bytesRead--;
       case (' ') : bytesRead--;
       default : break;
      }
      
      continue;
     }

     break;
    }
   
     ////CONTINUE HERE
    ///Make this function specific for the new arquitecture of Memory and Memory monitor
    ///save and make stay open the file for read the memory info if OpenGL not have the knowledge of the vendor
   // std::string_view vH {bufferRead, static_cast<size_t>(bytesRead)};
    BT_StringView vendorHex(bufferRead, static_cast<size_t>(bytesRead));
    if(vendorHex != vendor)
    {
     continue; 
    }
 
    readVendor.close_file();
     
    BT_String dir_vramUsed { pathDir_device + "/mem_info_vram_used"};
    fileSys::fileStream usedVram_File {dir_vramUsed, BF_Ios::o_readF, BF_Ios::op_standard};
    
    if(!usedVram_File.is_open())
    {
     return false;
    }

    BT_StringID vramDeviceDir_ID { brii::save_str_hash(pathDir_device, BF_locString::directories_user_str_t) };

    memoryMonitor_linkApp->insert_GPUmemMonitor(
    GPU_MemoryMonitor
      {
       vramDeviceDir_ID,
       std::move(usedVram_File) ///move the filesStream file
      }
    );
 
 ///CONTINUE HERE
    ///only save the used VRAM file in the GPU_memoryMonitor
    ///see IGraphics_OpenGL.cpp for more information

   return true;
  }
   
   

  }
 }


  return false; 
 }

 MemoryMonitor::MemoryMonitor(){};
 MemoryMonitor::~MemoryMonitor(){};
  
 void MemoryMonitor::insert_GPUmemMonitor(GPU_MemoryMonitor in_GPUmemMonitor)
 {

  files_memMonitor_activate = true;
 }

 GPU_MemoryMonitor& MemoryMonitor::get_GPUmemMonitor() 
 {
  return gpu_memMonitor; 
 }

 BT_u64 MemoryMonitor::get_TotalVRAM()
 {
  if(files_memMonitor_activate)
  { 
   BT_String dir_vramTotal { BT_String(brii::get_str(gpu_memMonitor.dir_MemInfo)) + "/mem_info_vram_total"};
   fileSys::fileStream totalVram_File {dir_vramTotal, BF_Ios::o_readF, BF_Ios::op_standard};
   ///open and read the file "mem_info_vram_total" with the directory device in linux

  }

  else
  {
   const long pages { sysconf(_SC_PHYS_PAGES) };
   const long pageSize { sysconf(_SC_PAGE_SIZE) };
 
   if(pages > 0 && pageSize > 0)
   {
    return (pages * pageSize) / 2ULL; 
   }

  }
  
  return 0ULL;
 }

 BT_u64 get_CurrentUsedVRAM()
 {
 
 }

}


namespace app_BriiEngine
{ 
 void link_MemoryMonitorPlatform(brii::MemoryMonitor* memMonitor)
 {
  brii::memoryMonitor_linkApp = memMonitor;
 }

 void link_MemoryManagerPlatform(brii::MemoryManager* memManager)
 {
  brii::memoryManager_linkApp = memManager;
 }
}
