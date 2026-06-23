#include "FieldDeclaration.h"
using namespace std;



FieldDeclaration::FieldDeclaration(string &type, string &name, int subId2) {
	Space::type = "FieldDeclaration";
	this->type = type;
	this->name = name;
	this->subId2 = subId2;
}

FieldDeclaration::FieldDeclaration(string &type, string &name, int subId2, long begIndex, long begLine, long endIndex, long endLine) {
	Space::type = "FieldDeclaration";
	this->type = type;
	this->name = name;
	this->subId2 = subId2;

	this->begIndex = begIndex;
	this->begLine = begLine;
	this->endIndex = endIndex;
	this->endLine = endLine;
}

FieldDeclaration::FieldDeclaration() {
	Space::type = "FieldDeclaration";
}

FieldDeclaration::~FieldDeclaration() {
}
