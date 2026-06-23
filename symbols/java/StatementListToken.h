#pragma once
#include <memory>
#include <deque>
#include "StatementEntity.h"
#include "../Token.h"

using namespace std;



class StatementListToken : public Token  {


public:  deque<P_StatementEntity> list;

public: long begIndex2 = -1;	//词法流位置
public: long begLineNum2 = -1;	//词法流位置
public: long endIndex2 = -1;
public: long endLineNum2 = -1;


public: StatementListToken();
public: virtual ~StatementListToken();

};

typedef std::shared_ptr<StatementListToken> P_StatementListToken;