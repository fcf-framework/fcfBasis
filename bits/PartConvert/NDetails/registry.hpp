#ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__REGISTRY_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__REGISTRY_HPP___

#include "../ConverterRegistration.hpp"
#include "../ConvertFormat.hpp"

namespace fcf {
  struct  DefaultCrossConvert {
  };

  struct  IntPointerCrossConvert {
  };

  struct  BoolCrossConvert {
  };
} // fcf namespace

FCF_TYPE_REGISTRATION(fcf::DefaultConvertFormat, "fcf::DefaultConvertFormat", 0);

FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, char);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, const char*, true, false);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, char*, true, false);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, unsigned char);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, short);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, unsigned short);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, int);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, unsigned int);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, long long);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, unsigned long long);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, long int);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, unsigned long int);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, float);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, double);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, long double);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, std::string);
FCF_CONVERTER_GROUP_APPEND_TYPE(DefaultCrossConvert, fcf::Variant);
FCF_CONVERTER_REGISTRATION(DefaultCrossConvert, DefaultCrossConvert);

FCF_CONVERTER_GROUP_APPEND_TYPE(IntPointerCrossConvert, int*);
FCF_CONVERTER_GROUP_APPEND_TYPE(IntPointerCrossConvert, unsigned int*);
FCF_CONVERTER_REGISTRATION(IntPointerCrossConvert, IntPointerCrossConvert);


FCF_CONVERTER_GROUP_APPEND_TYPE(BoolCrossConvert, bool);
FCF_CONVERTER_GROUP_APPEND_TYPE(BoolCrossConvert, std::string);
FCF_CONVERTER_REGISTRATION(BoolCrossConvert, BoolCrossConvert);



#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__REGISTRY_HPP___
