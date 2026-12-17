#ifndef __JVX_READWRITE_FILE__H__
#define __JVX_READWRITE_FILE__H__

jvxErrorType
jvx_writeContentToFile(std::string fName, const std::string& writeContentStr, AYF::IjvxCrypt* theCryptor = NULL);

jvxErrorType
jvx_readContentFromFile(std::string fName, std::string& storeContent, AYF::IjvxCrypt* theCryptor = NULL);

#endif
