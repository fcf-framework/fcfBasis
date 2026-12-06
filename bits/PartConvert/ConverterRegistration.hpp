#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_HPP___

#include "converterRegistrationFunction.hpp"
#include "NDetails/ConverterRegistrar.hpp"

namespace fcf{

  template <typename TDestination, typename TSource, int UnstaticCounter>
  struct ConverterRegistration {
    inline ConverterRegistration() {
      NDetails::ConverterRegistrar<TDestination, TSource, UnstaticCounter>();
    }
  };


} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_HPP___
