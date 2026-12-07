#ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__CONVERTER_REGISTRAR_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__CONVERTER_REGISTRAR_HPP___

#include "../converterRegistrationFunction.hpp"


namespace fcf{
  namespace NDetails {

    template <bool EnableFrontConvert = true, bool EnableBackConvert = true>
    struct ConverterGroupItemRegistrarFlags {
      enum { ENABLE_FRONT_CONVERT = EnableFrontConvert  };\
      enum { ENABLE_BACK_CONVERT  = EnableBackConvert  };\
    };





    template <typename TCrossConvert, int Index>
    struct ConverterGroupItemRegistrarMarker;

    template <typename TCrossConvert, int UnstaticCounter, int Index, typename = void>
    struct ConverterGroupItemRegistrarMarkerExists{
      enum { value = false };
    };

    template <typename TCrossConvert, int UnstaticCounter, int Index>
    struct ConverterGroupItemRegistrarMarkerExists<TCrossConvert, UnstaticCounter, Index, decltype(void(ConverterGroupItemRegistrarMarker<TCrossConvert, Index>()))>{
      enum { value = true };
    };

    template <typename TCrossConvert, int UnstaticCounter, int Index = -1, bool Exists = true>
    struct ConverterGroupItemRegistrarMarkerEnd {
      enum { value = ConverterGroupItemRegistrarMarkerEnd<TCrossConvert, UnstaticCounter, Index + 1, ConverterGroupItemRegistrarMarkerExists<TCrossConvert, UnstaticCounter, Index+1>::value  >::value } ;
    };

    template <typename TCrossConvert, int UnstaticCounter, int Index>
    struct ConverterGroupItemRegistrarMarkerEnd<TCrossConvert, UnstaticCounter, Index, false> {
      enum { value = Index } ;
    };





    template <typename TGroup, typename TType, unsigned int UnstaticCounter, typename TFormat, bool FrontDirect, int GroupItemIndex, bool GroupItemIndexExists>
    struct ConverterRegistrarHandler {
      ConverterRegistrarHandler();
    };

    template <typename TGroup, typename TType, unsigned int UnstaticCounter, typename TFormat, bool FrontDirect, int GroupItemIndex>
    struct ConverterRegistrarHandler<TGroup, TType, UnstaticCounter, TFormat, FrontDirect, GroupItemIndex, false> {
    };





    template <typename TDestination, typename TSource, typename TFormat, bool FrontDirect>
    struct ConverterRegistrarSimpleHandler {
      ConverterRegistrarSimpleHandler(){
        converterRegistration<TDestination, TSource, TFormat>();
      };
    };

    template <typename TDestination, typename TSource, typename TFormat>
    struct ConverterRegistrarSimpleHandler<TDestination, TSource, TFormat, false> {
      ConverterRegistrarSimpleHandler(){
        converterRegistration<TSource, TDestination, TFormat>();
      };
    };





    template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat, bool FrontDirect, bool BackEnable, bool TDestinationIsGroup, bool TSourceIsGroup>
    struct ConverterRegistrarTreeSelector {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarSimpleHandler<TDestination, TSource, TFormat, FrontDirect>();
      };
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat, bool FrontDirect, bool BackEnable>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, BackEnable, true, false> {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarHandler<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, 0, ConverterGroupItemRegistrarMarkerExists<TDestination, UnstaticCounter, 0>::value>();
      };
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat, bool FrontDirect>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, true, false, true> {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarHandler<TSource, TDestination, UnstaticCounter, TFormat, !FrontDirect, 0, ConverterGroupItemRegistrarMarkerExists<TSource, UnstaticCounter, 0>::value>();
      };
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat, bool FrontDirect>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, false, false, true> {
    };


    template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat, bool FrontDirect, bool BackEnable>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, BackEnable, true, true> {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarHandler<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, 0, ConverterGroupItemRegistrarMarkerExists<TDestination, UnstaticCounter, 0>::value>();
      };
    };





    template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat, bool FrontDirect = true, bool Enable = true, bool BackEnable = true>
    struct ConverterRegistrar {
      ConverterRegistrar() {
        enum { DestinationIsGroup = ConverterGroupItemRegistrarMarkerEnd<TDestination, UnstaticCounter>::value != 0 ? 1 : 0 };
        enum { SourceIsGroup = ConverterGroupItemRegistrarMarkerEnd<TSource, UnstaticCounter>::value != 0 ? 1 : 0};
        ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, BackEnable, DestinationIsGroup, SourceIsGroup>();
      }
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat, bool FrontDirect, bool BackEnable>
    struct ConverterRegistrar<TDestination, TSource, UnstaticCounter, TFormat, FrontDirect, false, BackEnable> {
      ConverterRegistrar() {
      }
    };




    template <typename TGroup, typename TType, unsigned int UnstaticCounter, typename TFormat, bool FrontDirect, int GroupItemIndex, bool GroupItemIndexExists>
    ConverterRegistrarHandler<TGroup, TType, UnstaticCounter, TFormat, FrontDirect, GroupItemIndex, GroupItemIndexExists>::ConverterRegistrarHandler() {
      typedef typename ConverterGroupItemRegistrarMarker<TGroup, GroupItemIndex>::type GroupItemType;

      enum { EnableFrontConvert = ConverterGroupItemRegistrarMarker<TGroup, GroupItemIndex>::ENABLE_FRONT_CONVERT };
      enum { EnableBackConvert = ConverterGroupItemRegistrarMarker<TGroup, GroupItemIndex>::ENABLE_BACK_CONVERT };
      enum { Enable     = (FrontDirect && EnableFrontConvert)  || (!FrontDirect && EnableBackConvert)  };
      enum { BackEnable = (!FrontDirect && EnableFrontConvert) || (FrontDirect && EnableBackConvert)  };

      ConverterRegistrar<GroupItemType, TType, UnstaticCounter, TFormat, FrontDirect, BackEnable, Enable>();

      ConverterRegistrarHandler<TGroup,
                                TType,
                                UnstaticCounter,
                                TFormat,
                                FrontDirect,
                                GroupItemIndex + 1,
                                ConverterGroupItemRegistrarMarkerExists<TGroup, UnstaticCounter, GroupItemIndex + 1>::value>();
    }


  } // NDetails
} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__CONVERTER_REGISTRAR_HPP___
