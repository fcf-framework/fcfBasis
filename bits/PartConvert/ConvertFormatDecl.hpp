#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_DECL_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_DECL_HPP___

#include <mutex>
#include "../../bits/PartType/TypeIndex.hpp"
namespace fcf{

  struct FCF_BASIS_API ConvertFormatBase {
    protected:
      static size_t _append(TypeIndex a_typeFormatIndex);
    private:
      typedef std::map<TypeIndex, size_t> IndexMap;
      static IndexMap&   _indexes();
      static std::mutex& _mutex();
  };

  template <typename TFormat>
  struct ConvertFormatBasic : public ConvertFormatBase {
    static size_t index();

    inline operator size_t() const{
      return index();
    }
  };

  struct DefaultConvertFormat : public ConvertFormatBasic<DefaultConvertFormat> {
  };

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FORMAT_DECL_HPP___
