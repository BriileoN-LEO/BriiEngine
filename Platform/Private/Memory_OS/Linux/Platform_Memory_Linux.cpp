
#include "Public/Platform_Brii/Platform_Memory.h"
#include "Public/Platform_Brii/Platform_FileSystem.h"
#include <unistd.h>

namespace brii
{
 //Find the card0 prefix with the name correctly, it could be any number of card
 static bool drmCardFilter(const BT_String& name)
 { 
  if(name.str_len() > 5 || name.str_len() != 5 || name.compare(0, 4, "card") != 0)
  {
   return false;
  } 
 
  return std::isdigit(name[4]);
 }

 BT_u64 platform_QuerySystemVRAMFallbackBytes(const char* vendor)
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
     return 0ULL;   
    }
   

   for(const auto& entryDir : fileSys::directory(dirPath))
   {
     //inspect if the file in the directory is named "card#" 
    const char* nameEntry {entryDir.name};
    if(!drmCardFilter(nameEntry))
    {
     continue;
    }

    BT_String cardName {dirPath.name + BT_String("/") + nameEntry};
    fileSys::path dirPathCard {cardName.Tchar_ptr()};
   
    if(dirPathCard.status == fileSys::DirectoryPath || vendor != nullptr)
    {

     
    }
 
   }
   

  ///CONTINUE HERE
 ///Iterate from all the directory files
 ///find the OpenGL vendor active in the loop of all the video cards in the file "dirPath"
 ///for example
 ///vendor active OpenGL = "NVIDIA"
 ///
 ///LOOP
 ///{
 /// card0 = "AMD" : Not correct, probably internal graphics
 /// card1 = "NVIDIA : Correct, linked with the Nvidia Vendor
 ///}

  }
 


 //if not exits, identify the iGPU with share memory
  const long pages { sysconf(_SC_PHYS_PAGES) };
  const long pageSize { sysconf(_SC_PAGE_SIZE) };
 
  if(pages > 0 && pageSize > 0)
  {
   return (pages * pageSize) / 2ULL; 
  }


  return 0ULL;
 }

}
