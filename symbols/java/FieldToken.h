#pragma once
#include <memory>
#include <string>
#include "../Token.h"
using namespace std;



class FieldToken : public Token {

public:  bool  isPrimitiveType;
public:  string  unannType;
public:  string  name;
public:  int  dimNum;
public: bool isMultiParameters;
public: bool isReceiverParameter;

public: long begIndex2 = -1;	//词法流位置
public: long begLineNum2 = -1;	//词法流位置
public: long endIndex2 = -1;
public: long endLineNum2 = -1;

public: FieldToken();
public: virtual ~FieldToken();

};

typedef std::shared_ptr<FieldToken> P_FieldToken;