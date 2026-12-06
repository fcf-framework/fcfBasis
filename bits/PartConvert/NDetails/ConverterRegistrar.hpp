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





    template <typename TGroup, typename TType, unsigned int UnstaticCounter, bool FrontDirect, int GroupItemIndex, bool GroupItemIndexExists>
    struct ConverterRegistrarHandler {
      ConverterRegistrarHandler();
    };

    template <typename TGroup, typename TType, unsigned int UnstaticCounter, bool FrontDirect, int GroupItemIndex>
    struct ConverterRegistrarHandler<TGroup, TType, UnstaticCounter, FrontDirect, GroupItemIndex, false> {
    };





    template <typename TDestination, typename TSource, bool FrontDirect>
    struct ConverterRegistrarSimpleHandler {
      ConverterRegistrarSimpleHandler(){
        converterRegistration<TDestination, TSource>();
      };
    };

    template <typename TDestination, typename TSource>
    struct ConverterRegistrarSimpleHandler<TDestination, TSource, false> {
      ConverterRegistrarSimpleHandler(){
        converterRegistration<TSource, TDestination>();
      };
    };





    template <typename TDestination, typename TSource, int UnstaticCounter, bool FrontDirect, bool BackEnable, bool TDestinationIsGroup, bool TSourceIsGroup>
    struct ConverterRegistrarTreeSelector {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarSimpleHandler<TDestination, TSource, FrontDirect>();
      };
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, bool FrontDirect, bool BackEnable>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, FrontDirect, BackEnable, true, false> {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarHandler<TDestination, TSource, UnstaticCounter, FrontDirect, 0, ConverterGroupItemRegistrarMarkerExists<TDestination, UnstaticCounter, 0>::value>();
      };
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, bool FrontDirect>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, FrontDirect, true, false, true> {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarHandler<TSource, TDestination, UnstaticCounter, !FrontDirect, 0, ConverterGroupItemRegistrarMarkerExists<TSource, UnstaticCounter, 0>::value>();
      };
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, bool FrontDirect>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, FrontDirect, false, false, true> {
      ConverterRegistrarTreeSelector(){
      };
    };


    template <typename TDestination, typename TSource, int UnstaticCounter, bool FrontDirect, bool BackEnable>
    struct ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, FrontDirect, BackEnable, true, true> {
      ConverterRegistrarTreeSelector(){
        ConverterRegistrarHandler<TDestination, TSource, UnstaticCounter, FrontDirect, 0, ConverterGroupItemRegistrarMarkerExists<TDestination, UnstaticCounter, 0>::value>();
      };
    };





    template <typename TDestination, typename TSource, int UnstaticCounter, bool FrontDirect = true, bool Enable = true, bool BackEnable = true>
    struct ConverterRegistrar {
      ConverterRegistrar() {
        enum { DestinationIsGroup = ConverterGroupItemRegistrarMarkerEnd<TDestination, UnstaticCounter>::value != 0 ? 1 : 0 };
        enum { SourceIsGroup = ConverterGroupItemRegistrarMarkerEnd<TSource, UnstaticCounter>::value != 0 ? 1 : 0};
        ConverterRegistrarTreeSelector<TDestination, TSource, UnstaticCounter, FrontDirect, BackEnable, DestinationIsGroup, SourceIsGroup>();
      }
    };

    template <typename TDestination, typename TSource, int UnstaticCounter, bool FrontDirect, bool BackEnable>
    struct ConverterRegistrar<TDestination, TSource, UnstaticCounter, FrontDirect, false, BackEnable> {
      ConverterRegistrar() {
      }
    };




    template <typename TGroup, typename TType, unsigned int UnstaticCounter, bool FrontDirect, int GroupItemIndex, bool GroupItemIndexExists>
    ConverterRegistrarHandler<TGroup, TType, UnstaticCounter, FrontDirect, GroupItemIndex, GroupItemIndexExists>::ConverterRegistrarHandler() {
      typedef typename ConverterGroupItemRegistrarMarker<TGroup, GroupItemIndex>::type GroupItemType;

      enum { EnableFrontConvert = ConverterGroupItemRegistrarMarker<TGroup, GroupItemIndex>::ENABLE_FRONT_CONVERT };
      enum { EnableBackConvert = ConverterGroupItemRegistrarMarker<TGroup, GroupItemIndex>::ENABLE_BACK_CONVERT };
      enum { Enable     = (FrontDirect && EnableFrontConvert)  || (!FrontDirect && EnableBackConvert)  };
      enum { BackEnable = (!FrontDirect && EnableFrontConvert) || (FrontDirect && EnableBackConvert)  };

      ConverterRegistrar<GroupItemType, TType, UnstaticCounter, FrontDirect, BackEnable, Enable>();

      ConverterRegistrarHandler<TGroup, 
                                TType, 
                                UnstaticCounter,
                                FrontDirect,
                                GroupItemIndex + 1, 
                                ConverterGroupItemRegistrarMarkerExists<TGroup, UnstaticCounter, GroupItemIndex + 1>::value>();
    }

    
    
    
    
    
    
    
    
    
  } // NDetails
} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__CONVERTER_REGISTRAR_HPP___
