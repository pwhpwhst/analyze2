#include "InterfaceMethodDeclaration.h"
using namespace std;





InterfaceMethodDeclaration::InterfaceMethodDeclaration() {
	Space::type = "InterfaceMethodDeclaration";
}


InterfaceMethodDeclaration::InterfaceMethodDeclaration(string &type, string &name) {
	Space::type = "InterfaceMethodDeclaration";
	this->type = type;
	this->name = name;
}

InterfaceMethodDeclaration::InterfaceMethodDeclaration(string &type, string &name, long begIndex, long begLine, long endIndex, long endLine) {
	Space::type = "MethodDeclaration";
	this->type = type;
	this->name = name;

	this->begIndex = begIndex;
	this->begLine = begLine;
	this->endIndex = endIndex;
	this->endLine = endLine;
}

InterfaceMethodDeclaration::~InterfaceMethodDeclaration() {
}
