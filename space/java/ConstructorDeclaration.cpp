#include "ConstructorDeclaration.h"
using namespace std;





ConstructorDeclaration::ConstructorDeclaration() {
	Space::type = "ConstructorDeclaration";
}

ConstructorDeclaration::ConstructorDeclaration(string &name) {
	Space::type = "ConstructorDeclaration";
	this->name = name;
}

ConstructorDeclaration::ConstructorDeclaration(string &name, long begIndex, long begLine, long endIndex, long endLine) {
	Space::type = "ConstructorDeclaration";
	this->name = name;

	this->begIndex = begIndex;
	this->begLine = begLine;
	this->endIndex = endIndex;
	this->endLine = endLine;
}


ConstructorDeclaration::~ConstructorDeclaration() {
}
