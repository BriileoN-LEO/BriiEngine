#pragma once

#include "String/stringID_brii.h"
#include "Settings/Settings_locString.h"


class Brii_localizationString
{
 private:
 BT_HashTable<BT_StringID, BT_String, hash_BT_StringID> string_container{}; 
 size_t limits_hashTable{}; ///DEFINE the max values that the hash table could save 
 BF_locString::category locStr_category{}; 

 public: 
 Brii_localizationString() = default;
 Brii_localizationString(BF_locString::category locStr_category, size_t limits_hashTable);

// BT_StringID save_stringAndGetID(BT_String locStr); DEPRICATE

 ///this function save str | false == the string exists | true == string saved correctly
 bool save_str(BT_String str, BT_StringID strID);

 ///Find in the hash table if the string exists with the stringID
 const char* get_str_ByID(BT_StringID& strID) const;
 //BT_String* get_str_byID(BT_StringID* stringID);
 //BT_String* get_str_byID(BT_StringID stringID);

 bool delete_str(BT_StringID& str_ID);
 //bool delete_str(BT_StringID str_ID);

};

using BC_locStr = Brii_localizationString;

///MAKE A ENUM CLASS TO JUMP
///This enum class contains all the types of containers that i will create, then 
class Brii_locString_Manager
{
 private: 
 std::array<BT_UniquePtr<BC_locStr>, BF_locString::loc_container_size> localization_strings;
 std::unique_ptr<std::string> empty_str; //This string is used if there are not find any string in containers
 
 public:

 explicit constexpr Brii_locString_Manager() : empty_str(std::make_unique<std::string>("empty_str"))
 {
  localization_strings[BF_locString::log_hashTable_p] = BTL::make_unique<BC_locStr>(BF_locString::log_str_t, BF_locString::log_hashT_size);
  localization_strings[BF_locString::directories_user_hashTable_p] = BTL::make_unique<BC_locStr>(BF_locString::directories_user_str_t, BF_locString::directories_user_hashT_size);
  localization_strings[BF_locString::directories_log_hashTable_p] = BTL::make_unique<BC_locStr>(BF_locString::directories_log_str_t, BF_locString::directories_log_hashT_size);
  localization_strings[BF_locString::directories_assetsModel_hashTable_p] = BTL::make_unique<BC_locStr>(BF_locString::directories_assets_model_str_t, BF_locString::directories_assetsModel_hashT_size);
  localization_strings[BF_locString::briiEngine_presets_hashTable_p] = BTL::make_unique<BC_locStr>(BF_locString::briiEngine_presets_str_t, BF_locString::brii_engine_presets_size);
  localization_strings[BF_locString::briiEngine_user_hashTable_p] = BTL::make_unique<BC_locStr>(BF_locString::briiEngine_user_str_t, BF_locString::brii_engine_user_size);
 localization_strings[BF_locString::RHI_user_hashTable_p] = BTL::make_unique<BC_locStr>(BF_locString::RHI_str_t, BF_locString::rhi_size);

//  BT_UniquePtr<int> v = BTL::make_unique<int>(1);
 }

  BC_locStr* operator[](const size_t* idx);

  ///BUILD HERE TO SAVE the strings read from CSV file
 
  //this function save str in the hashTable selected | false == the string exists | true == string saved correctly
  bool save_str_byCategory(BT_String& str, BT_StringID& strID, BF_locString::category& locStr_category);

  const char* get_str_byIdx(BT_StringID& strID, size_t& locStr_idx) const;
  const char* get_empty_str() const;

  BC_locStr* get_locStr_byCategory(BF_locString::category locStr_category); 

  bool delete_str(BT_StringID&, size_t& locStr_idx);

 // void destroy();
//  BT_String* get_str_byCategory(BT_StringID stringID, BF_locString::category locStr_category);
//  BT_String* get_str_byCategory(BT_StringID* stringID, BF_locString::category locStr_category);
   
//  BT_String* get_str_byPos(BT_StringID stringID, size_t locStr_pos);
//  BT_String* get_str_byPos(BT_StringID* stringID, size_t locStr_pos);


 ////CONTINUE BUILDING the loc to find in all locStr the strings by ID 

  
 ////CONTINUE HERE TO ABSTRACT MORE THE UNIQUE POINTER, to not put std::make_unique
  ///then implement in the file sistem the functions to find in all categories of directory the ID to get the directory string
 
  ///remember to link the loc_strManager from app_BriiEngine 

};

using BC_locStrManager = Brii_locString_Manager;


///put all the clases from this .h inside the namespace brii 
namespace brii
{
 using locString_Manager = Brii_locString_Manager;
}



