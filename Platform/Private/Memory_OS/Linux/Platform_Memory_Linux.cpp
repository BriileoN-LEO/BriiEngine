
#include "Public/Platform_Brii/Platform_Memory.h"
#include "Public/Platform_Brii/Platform_FileSystem.h"

namespace brii
{
 //Find the card0 prefix with the name correctly, it could be any number of card
 static bool drmCardFilter(const BT_String& name)
 { 
  if(name.str_len() > 5 || name.compare(0, 4, "card") != 0)
  {
   return false;
  } 
 
  return std::isdigit(name[4]);
 }

 BT_u64 platform_QuerySystemVRAMFallbackBytes(const char* vendor)
 {
  //GET THE MEMORY VRAM of GPU
  fileSys::path dirPath {"/sys/class/drm"}; 
  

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

}
