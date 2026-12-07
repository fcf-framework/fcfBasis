#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_DECL_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_DECL_HPP___

#include <mutex>
#include "../../bits/PartType/TypeIndex.hpp"
namespace fcf{

  typedef size_t FormatIndex;

  struct FCF_BASIS_API ConvertFormatBase {
    protected:
      static FormatIndex _append(TypeIndex a_typeFormatIndex);
    private:
      typedef std::map<TypeIndex, size_t> IndexMap;
      static IndexMap&   _indexes();
      static std::mutex& _mutex();
  };

  template <typename TFormat>
  struct ConvertFormatBasic : public ConvertFormatBase {
    static FormatIndex index();

    inline operator FormatIndex() const{
      return index();
    }
  };

  struct DefaultConvertFormat : public ConvertFormatBasic<DefaultConvertFormat> {
  };

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_DECL_HPP___
