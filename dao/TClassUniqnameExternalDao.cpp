
#include "TClassUniqnameExternalDao.h"
#pragma comment(lib,"libmysql.lib")
#include <mysql.h>
#include <sstream>
#include <iostream>
#include "../Util/Util.h"
using namespace std;
P_TClassUniqnameExternalDao TClassUniqnameExternalDao::instance = nullptr;


TClassUniqnameExternalDao::TClassUniqnameExternalDao() {
}

TClassUniqnameExternalDao::~TClassUniqnameExternalDao() {
}

P_TClassUniqnameExternalDao TClassUniqnameExternalDao::getInstance() {
	if (instance == nullptr) {
		instance = P_TClassUniqnameExternalDao(new TClassUniqnameExternalDao);
	}
	return instance;
};



void TClassUniqnameExternalDao::insertList(vector<unordered_map<string, string>> &list) {
	if (list.size() == 0) {
		return;
	}
	MYSQL conn;
	int res;
	mysql_init(&conn);
	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {
		ostringstream sql_os;
		sql_os << "insert into class_uniqname_external(appName,uniqName,uniqName2) ";
		sql_os << "values";
		for (int i1 = 0; i1 < list.size(); i1++) {
			sql_os << "(";
			sql_os << "'" << list[i1]["appName"] << "'"<< ",";
			sql_os << "'" << list[i1]["uniqName"] << "'"<< ",";
			sql_os << "'" << list[i1]["uniqName2"] << "'";
			sql_os << ")";
			if (i1 != (list.size() - 1)) {
				sql_os << ",";
			}
		}
		//Util::log(sql_os.str()); 
		res = mysql_query(&conn, sql_os.str().data());
		mysql_close(&conn);
	}
}



void TClassUniqnameExternalDao::queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list) {

	result_list.clear();
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {

		ostringstream sql_os;
		string col[] = { "appName","uniqName","uniqName2" };

		unordered_map<string, int> col_map;
		for (int i1 = 0; i1 < 3; i1++) {
			col_map[col[i1]] = i1;
		}
		sql_os << "select  appName,uniqName,uniqName2 from class_uniqname_external ";
		sql_os << "where 1=1 ";
		//if (transfer_map.find("md5") != transfer_map.end()) {
		//	sql_os << "and md5 =" << "'" << transfer_map["md5"] << "'" << " ";
		//}
		//sql_os << "order by interal_id" << " ";

		if (mysql_query(&conn, sql_os.str().data()) == 0) {
			MYSQL_RES *mysql_result = mysql_store_result(&conn);
			long num_row = mysql_num_rows(mysql_result);
			for (size_t i1 = 0; i1 < num_row; i1++) {
				mysql_row = mysql_fetch_row(mysql_result);
				result_list.push_back(unordered_map<string, string>());
				result_list.back()["appName"] = mysql_row[col_map["appName"]];
				result_list.back()["uniqName"] = mysql_row[col_map["uniqName"]];
				result_list.back()["uniqName2"] = mysql_row[col_map["uniqName2"]];
			}
			mysql_free_result(mysql_result);
		}
		mysql_close(&conn);
	}
}


void TClassUniqnameExternalDao::deleteRecord(unordered_map<string, string> &transfer_map) {
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	//if (transfer_map.count("md5") == 0) {
	//	return;
	//}

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {

		ostringstream sql_os;


		sql_os << "delete from class_uniqname_external ";
		sql_os << "where 1=1 ";
		//if (transfer_map.find("md5") != transfer_map.end()) {
		//	sql_os << "and md5 =" << "'" << transfer_map["md5"] << "'" << " ";
		//}
		mysql_query(&conn, sql_os.str().data());

		mysql_close(&conn);
	}

}

