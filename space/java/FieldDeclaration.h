#pragma once
#include "Space.h"
#include "FieldDeclaration.h"
using namespace std;



class FieldDeclaration : public Space {

public: string type;
public: string name;
public: int subId2;

public: FieldDeclaration();
public: FieldDeclaration(string &type, string &name, int subId2);
public: FieldDeclaration(string &type, string &name, int subId2, long begIndex, long begLine, long endIndex, long endLine);
public: virtual ~FieldDeclaration();

};

