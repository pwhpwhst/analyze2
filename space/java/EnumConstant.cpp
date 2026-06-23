#include "EnumConstant.h"
using namespace std;





EnumConstant::EnumConstant() {
	type = "EnumConstant";
}

EnumConstant::EnumConstant(string &name) {
	type = "EnumConstant";
	this->name = name;
}

EnumConstant::EnumConstant(string &name, long begIndex, long begLine, long endIndex, long endLine) {
	type = "EnumConstant";
	this->name = name;

	this->begIndex = begIndex;
	this->begLine = begLine;
	this->endIndex = endIndex;
	this->endLine = endLine;
}




EnumConstant::~EnumConstant() {
}
