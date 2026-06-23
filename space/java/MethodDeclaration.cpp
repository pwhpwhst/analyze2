#include "MethodDeclaration.h"
using namespace std;





MethodDeclaration::MethodDeclaration() {
	Space::type = "MethodDeclaration";
}

MethodDeclaration::MethodDeclaration(string &type, string &name) {
	Space::type = "MethodDeclaration";
	this->type = type;
	this->name = name;
}


MethodDeclaration::MethodDeclaration(string &type, string &name, long begIndex, long begLine, long endIndex, long endLine) {
	Space::type = "MethodDeclaration";
	this->type = type;
	this->name = name;

	this->begIndex = begIndex;
	this->begLine = begLine;
	this->endIndex = endIndex;
	this->endLine = endLine;
}


MethodDeclaration::~MethodDeclaration() {
}
