#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_HPP___

#include <mutex>
#include "ConvertFormat.hpp"
#include "NDetails/registry.hpp"


namespace fcf{

  #ifdef FCF_BASIS_IMPLEMENTATION
  FormatIndex ConvertFormatBase::_append(TypeIndex a_typeFormatIndex) {
    std::lock_guard<std::mutex> lock(_mutex());
    return _indexes().insert({a_typeFormatIndex, _indexes().size()}).first->second;
  }
  #endif

  #ifdef FCF_BASIS_IMPLEMENTATION
    ConvertFormatBase::IndexMap& ConvertFormatBase::_indexes() {
      static IndexMap map;
      return map;
    }
  #endif

  #ifdef FCF_BASIS_IMPLEMENTATION
    std::mutex& ConvertFormatBase::_mutex(){
      static std::mutex mutex;
      return mutex;
    }
  #endif

  template <typename TFormat>
  FormatIndex ConvertFormatBasic<TFormat>::index() {
    static FormatIndex staticIndex;
    static std::once_flag flag;

    std::call_once(flag, []() {
      TypeIndex formatTypeIndex = Type<TFormat>().index();
      staticIndex = ConvertFormatBase::_append(formatTypeIndex);
   });

    return staticIndex;
  }


} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_HPP___
