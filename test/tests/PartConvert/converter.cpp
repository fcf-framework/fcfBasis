#include <iostream>
#include "../../libraries/fcfTest/test.hpp"
#include "../../basis.hpp"

struct MyConvertFormat : public fcf::ConvertFormatBasic<MyConvertFormat> {
};

FCF_TYPE_REGISTRATION(MyConvertFormat, "MyConvertFormat", 0);

FCF_TEST_DECLARE("fcfBasis", "Convert", "converter"){
  {
    size_t defIndex = fcf::DefaultConvertFormat::index();
    size_t myIndex = MyConvertFormat::index();

    FCF_TEST(defIndex == 0 || defIndex == 1, defIndex);
    FCF_TEST(myIndex == 0 || myIndex == 1, myIndex);
    FCF_TEST(myIndex != defIndex, myIndex, defIndex);
  }
  {
    std::vector<int> vec = {11, 12};
    FCF_TEST(vec[fcf::DefaultConvertFormat()] == 11 || vec[fcf::DefaultConvertFormat()] == 12);
    FCF_TEST(vec[MyConvertFormat()] == 11 || vec[MyConvertFormat()] == 12);
    FCF_TEST(vec[MyConvertFormat()] != vec[fcf::DefaultConvertFormat()]);
  }
}

