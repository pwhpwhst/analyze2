
#include "TRealParmaDao.h"
#pragma comment(lib,"libmysql.lib")
#include <mysql.h>
#include <sstream>
#include <iostream>
#include "../Util/Util.h"
using namespace std;
P_TRealParmaDao TRealParmaDao::instance = nullptr;


TRealParmaDao::TRealParmaDao() {
}

TRealParmaDao::~TRealParmaDao() {
}

P_TRealParmaDao TRealParmaDao::getInstance() {
	if (instance == nullptr) {
		instance = P_TRealParmaDao(new TRealParmaDao);
	}
	return instance;
};



void TRealParmaDao::insertList(vector<unordered_map<string, string>> &list) {
	if (list.size() == 0) {
		return;
	}
	MYSQL conn;
	int res;
	mysql_init(&conn);
	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {
		ostringstream sql_os;
		sql_os << "insert into real_parma(appName,fileId,subId,subId2,type,uniqName2,dimNum) ";
		sql_os << "values";
		for (int i1 = 0; i1 < list.size(); i1++) {
			sql_os << "(";
			sql_os << "'" << list[i1]["appName"] << "'"<< ",";
			sql_os << list[i1]["fileId"]  << ",";
			sql_os << list[i1]["subId"]  << ",";
			sql_os << list[i1]["subId2"]  << ",";
			sql_os << "'" << list[i1]["type"] << "'"<< ",";
			sql_os << "'" << list[i1]["uniqName2"] << "'" << ",";
			sql_os << list[i1]["dimNum"];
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



void TRealParmaDao::queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list) {

	result_list.clear();
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {

		ostringstream sql_os;
		string col[] = { "appName","fileId","subId","subId2","type","uniqName2","dimNum" };

		unordered_map<string, int> col_map;
		for (int i1 = 0; i1 < 7; i1++) {
			col_map[col[i1]] = i1;
		}
		sql_os << "select  appName,fileId,subId,subId2,type,uniqName2,dimNum from real_parma ";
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
				result_list.back()["fileId"] = mysql_row[col_map["fileId"]];
				result_list.back()["subId"] = mysql_row[col_map["subId"]];
				result_list.back()["subId2"] = mysql_row[col_map["subId2"]];
				result_list.back()["type"] = mysql_row[col_map["type"]];
				result_list.back()["uniqName2"] = mysql_row[col_map["uniqName2"]];
				result_list.back()["dimNum"] = mysql_row[col_map["dimNum"]];
			}
			mysql_free_result(mysql_result);
		}
		mysql_close(&conn);
	}
}


void TRealParmaDao::deleteRecord(unordered_map<string, string> &transfer_map) {
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	//if (transfer_map.count("md5") == 0) {
	//	return;
	//}

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {

		ostringstream sql_os;


		sql_os << "delete from real_parma ";
		sql_os << "where 1=1 ";
		//if (transfer_map.find("md5") != transfer_map.end()) {
		//	sql_os << "and md5 =" << "'" << transfer_map["md5"] << "'" << " ";
		//}
		mysql_query(&conn, sql_os.str().data());

		mysql_close(&conn);
	}

}

