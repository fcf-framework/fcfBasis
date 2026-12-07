#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_HPP___

#include <mutex>
#include "ConvertFormat.hpp"
#include "NDetails/registry.hpp"


namespace fcf{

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
  size_t ConvertFormatBasic<TFormat>::index() {
    static size_t staticIndex;
    static std::once_flag flag;

    std::call_once(flag, []() {
      TypeIndex formatTypeIndex = Type<TFormat>().index();
      std::lock_guard<std::mutex> lock(_mutex());
      staticIndex = _indexes().size();
      _indexes()[formatTypeIndex] = staticIndex;
   });

    return staticIndex;
  }


} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_HPP___
