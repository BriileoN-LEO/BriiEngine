
#include "Localization/Public/LocStr_Calls.h"
#include "Localization/LocalizationString_brii.h"
#include "Public/Platform_Brii/Log_System/Platform_logCalls.h"

static BC_locStrManager* internal_app_locStrManager{ nullptr}; ///See if is better to put this out side

namespace app_BriiEngine
{
 ////main localization strings from my BriiEngine
 void link_locStrManager(void* locStrM)
{
 internal_app_locStrManager = reinterpret_cast<BC_locStrManager*>(locStrM);
}


}


namespace private_LocStrCalls //this is for private function calls, only used by this file
{ 

  void save_str_in_locStr(BT_String& str, BT_StringID& strID, BF_locString::category& categoryStr) ///Save the str in LocStr from the engie
  {
   if(!internal_app_locStrManager->save_str_byCategory(str, strID, categoryStr))
   {
    ///CONTINUE HERE
    ///Register that the str is saved before
    ///continue making the calls for a str hashTable, then put this new function in the window creation SDL3_window.cpp to register the name of the window or save the string that requires the window that will be save.
    BRII_LOG_INFO(BF_log::loc_string_t, "the string it saved before");
   }
  }

  const char* get_str_in_locStr(BT_StringID& strID, size_t category_idx) 
  {
    return internal_app_locStrManager->get_str_byIdx(strID, category_idx);
  }

}


namespace brii
{
 ///this function finds in all the directories category the string of directories
/* BT_String* getStr_allDirCategory_f(BT_StringID* dir_str_ID)
 {
   for(BT_LocStr_Flags i = BF_locString::n_start_directories; i < BF_locString::n_directories_category_size; i++)
  {
   BT_String* str {internal_app_locStrManager->get_str_byPos(*dir_str_ID, i) };

   if(str != nullptr)
   {
    return str;
   }

  }
  return nullptr;
 }

 const BT_String* get_logStr(BT_StringID* logStrID)
 { 
  return internal_app_locStrManager->get_str_byCategory(logStrID, BF_locString::log_str_t);
 }
 
 const BT_String* get_Str(BT_StringID* strID)
 {
   for(BF_locString::BT_category i = BF_locString::n_start_StrStandard; i < BF_locString::n_end_StrStandard; i++)
  {
   const BT_String* str { internal_app_locStrManager->get_str_byPos(strID, i) };
   
   if(str != nullptr)
   {
    return str;
   }
  }  
   
  return nullptr;
 }
*/

 const char* get_str()
 {
  return internal_app_locStrManager->get_empty_str(); 
 }

 bool delete_str(BT_StringID strID)
 {
   size_t category_idx { Brii_StringFNV::get_idx_domain(strID) };   
   return internal_app_locStrManager->delete_str(strID, category_idx);
 }

}
