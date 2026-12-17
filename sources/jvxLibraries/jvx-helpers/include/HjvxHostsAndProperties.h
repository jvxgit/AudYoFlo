#ifndef __HJVXHOSTANDPROPERTIES_H__
#define __HJVXHOSTANDPROPERTIES_H__

jvxErrorType jvx_getReferencePropertiesObject(AYF::IjvxHost* theHost, jvx_propertyReferenceTriple* theTriple, const jvxComponentIdentification& tp);

jvxErrorType jvx_returnReferencePropertiesObject(AYF::IjvxHost* theHost, jvx_propertyReferenceTriple* theTriple, const jvxComponentIdentification& tp);

void jvx_findPropertyCategories_filter(std::vector<std::string>& propsCategory, AYF::IjvxAccessProperties* theProps, std::string filter);

void jvx_findPropertyCategories(std::vector<std::string>& propsCategory, jvx_propertyReferenceTriple& theTriple, std::string filter);

#endif
