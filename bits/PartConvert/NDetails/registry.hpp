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

FCF_CONVERTER_GROUP(DefaultCrossConvert, char);
FCF_CONVERTER_GROUP(DefaultCrossConvert, const char*, true, false);
FCF_CONVERTER_GROUP(DefaultCrossConvert, char*, true, false);
FCF_CONVERTER_GROUP(DefaultCrossConvert, unsigned char);
FCF_CONVERTER_GROUP(DefaultCrossConvert, short);
FCF_CONVERTER_GROUP(DefaultCrossConvert, unsigned short);
FCF_CONVERTER_GROUP(DefaultCrossConvert, int);
FCF_CONVERTER_GROUP(DefaultCrossConvert, unsigned int);
FCF_CONVERTER_GROUP(DefaultCrossConvert, long long);
FCF_CONVERTER_GROUP(DefaultCrossConvert, unsigned long long);
FCF_CONVERTER_GROUP(DefaultCrossConvert, long int);
FCF_CONVERTER_GROUP(DefaultCrossConvert, unsigned long int);
FCF_CONVERTER_GROUP(DefaultCrossConvert, float);
FCF_CONVERTER_GROUP(DefaultCrossConvert, double);
FCF_CONVERTER_GROUP(DefaultCrossConvert, long double);
FCF_CONVERTER_GROUP(DefaultCrossConvert, std::string);
FCF_CONVERTER_GROUP(DefaultCrossConvert, fcf::Variant);
FCF_CONVERTER_REGISTRATION(DefaultCrossConvert, DefaultCrossConvert);

FCF_CONVERTER_GROUP(IntPointerCrossConvert, int*);
FCF_CONVERTER_GROUP(IntPointerCrossConvert, unsigned int*);
FCF_CONVERTER_REGISTRATION(IntPointerCrossConvert, IntPointerCrossConvert);


FCF_CONVERTER_GROUP(BoolCrossConvert, bool);
FCF_CONVERTER_GROUP(BoolCrossConvert, std::string);
FCF_CONVERTER_REGISTRATION(BoolCrossConvert, BoolCrossConvert);



#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__REGISTRY_HPP___
