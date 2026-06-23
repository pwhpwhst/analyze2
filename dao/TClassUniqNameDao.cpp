#include "TClassUniqNameDao.h"
#pragma comment(lib,"libmysql.lib")
#include <mysql.h>
#include <sstream>
#include <iostream>
#include <set>
#include "../Util/Util.h"
using namespace std;
using namespace boost;

P_TClassUniqNameDao TClassUniqNameDao::instance = nullptr;


TClassUniqNameDao::TClassUniqNameDao() {
}

TClassUniqNameDao::~TClassUniqNameDao() {
}

P_TClassUniqNameDao TClassUniqNameDao::getInstance() {
	if (instance == nullptr) {
		instance = P_TClassUniqNameDao(new TClassUniqNameDao);
	}
	return instance;
};



void TClassUniqNameDao::insertList(vector<unordered_map<string, string>> &list) {
	if (list.size() == 0) {
		return;
	}
	MYSQL conn;
	int res;
	mysql_init(&conn);
	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {
		ostringstream sql_os;
		sql_os << "insert into class_uniqName(appName,fileId,subId,uniqName,uniqName2,package,unit) ";
		sql_os << "values";
		for (int i1 = 0; i1 < list.size(); i1++) {
			sql_os << "(";
			sql_os << "'" << list[i1]["appName"] << "'"<< ",";
			sql_os << list[i1]["fileId"]  << ",";
			sql_os << "'" << list[i1]["subId"] << "'"<< ",";
			sql_os << "'" << list[i1]["uniqName"] << "'" << ",";
			sql_os << "'" << list[i1]["uniqName2"] << "'" << ",";
			sql_os << "'" << list[i1]["package"] << "'" << ",";
			sql_os << "'" << list[i1]["unit"] << "'";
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



void TClassUniqNameDao::queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list) {

	result_list.clear();
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {

		ostringstream sql_os;
		string col[] = { "appName","fileId","subId","uniqName","uniqName2","package","unit" };

		unordered_map<string, int> col_map;
		for (int i1 = 0; i1 < 7; i1++) {
			col_map[col[i1]] = i1;
		}
		sql_os << "select  appName,fileId,subId,uniqName,uniqName2,package,unit from class_uniqName ";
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
				result_list.back()["uniqName"] = mysql_row[col_map["uniqName"]];
				result_list.back()["uniqName2"] = mysql_row[col_map["uniqName2"]];
				result_list.back()["package"] = mysql_row[col_map["package"]];
				result_list.back()["unit"] = mysql_row[col_map["unit"]];
			}
		}
		mysql_close(&conn);
	}
}


void TClassUniqNameDao::queryAllType(unordered_map<string, string> &transfer_map, unordered_map<string,unordered_map<string, string>> &result_set) {

	result_set.clear();
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {
		ostringstream sql_os;
		string col[] = { "uniqName2","type" };

		unordered_map<string, int> col_map;
		for (int i1 = 0; i1 < 2; i1++) {
			col_map[col[i1]] = i1;
		}

		if (transfer_map.find("appName") != transfer_map.end()) {
			sql_os << "select uniqName2, 'internal' from class_uniqname where appName =" << "'" << transfer_map["appName"] << "' ";
			sql_os << "union ";
			sql_os << "select uniqName2, 'external' from class_uniqname_external where appName =" << "'" << transfer_map["appName"] << "' ";
			sql_os << "union ";
			sql_os << "select uniqName2, 'external' from class_uniqname_public where appName =" << "'" << transfer_map["appName"] << "' ";
		}

		//cout << sql_os.str() << endl;

		if (mysql_query(&conn, sql_os.str().data()) == 0) {
			MYSQL_RES *mysql_result = mysql_store_result(&conn);
			long num_row = mysql_num_rows(mysql_result);
			for (size_t i1 = 0; i1 < num_row; i1++) {
				mysql_row = mysql_fetch_row(mysql_result);
				result_set[mysql_row[col_map["uniqName2"]]]={
					{"uniqName2",mysql_row[col_map["uniqName2"]]} ,
					{"type" , mysql_row[col_map["type"]]}
				};
			}
			mysql_free_result(mysql_result);
		}
		mysql_close(&conn);
	}
}



void TClassUniqNameDao::queryPublicType(unordered_map<string, string> &transfer_map, unordered_map<string,unordered_map<string, string>> &result_set) {

	result_set.clear();
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {
		ostringstream sql_os;
		string col[] = { "uniqName2","type" };

		unordered_map<string, int> col_map;
		for (int i1 = 0; i1 < 2; i1++) {
			col_map[col[i1]] = i1;
		}

		if (transfer_map.find("appName") != transfer_map.end()) {
			sql_os << "select uniqName2, 'external' from class_uniqname_public where appName =" << "'" << transfer_map["appName"] << "' ";
		}

		//cout << sql_os.str() << endl;

		if (mysql_query(&conn, sql_os.str().data()) == 0) {
			MYSQL_RES *mysql_result = mysql_store_result(&conn);
			long num_row = mysql_num_rows(mysql_result);
			for (size_t i1 = 0; i1 < num_row; i1++) {
				mysql_row = mysql_fetch_row(mysql_result);
				result_set[mysql_row[col_map["uniqName2"]]] = {
					{"uniqName2",mysql_row[col_map["uniqName2"]]} ,
					{"type" , mysql_row[col_map["type"]]}
				};
			}
			mysql_free_result(mysql_result);
		}
		mysql_close(&conn);
	}
}


void TClassUniqNameDao::queryImportedType(unordered_map<string, string> &transfer_map, unordered_map<string,vector<unordered_map<string, string>>> &result_map) {

	result_map.clear();
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {

		ostringstream sql_os;
		string col[] = { "fileId","uniqName2","type" };

		unordered_map<string, int> col_map;
		for (int i1 = 0; i1 <3; i1++) {
			col_map[col[i1]] = i1;
		}


		if (transfer_map.find("appName") != transfer_map.end()) {
				sql_os << "select raw_import.fileId fileId,uniqName2,'internal' from raw_import, class_uniqname ";
				sql_os << "where raw_import.appName =" << "'" << transfer_map["appName"] << "' ";
				sql_os << "and class_uniqname.appName =" << "'" << transfer_map["appName"] << "' ";
				if (transfer_map.find("fileId") != transfer_map.end()) {
					sql_os << "and raw_import.fileId =" << transfer_map["fileId"] << " ";
				}
				sql_os << "and (raw_import.content = class_uniqname.uniqName2 or class_uniqname.uniqName like concat(raw_import.content,'$%')) "  << " ";
				sql_os << "union" << " ";
				sql_os << "select raw_import.fileId fileId,uniqName2,'external' from raw_import, class_uniqname_external ";
				sql_os << "where raw_import.appName =" << "'" << transfer_map["appName"] << "' ";
				sql_os << "and class_uniqname_external.appName =" << "'" << transfer_map["appName"] << "' ";
				sql_os << "and (class_uniqname_external.uniqName2 = raw_import.content or class_uniqname_external.uniqName2 like  concat(raw_import.content,'.%'))" << " ";
				if (transfer_map.find("fileId") != transfer_map.end()) {
					sql_os << "and raw_import.fileId =" << transfer_map["fileId"] << " ";
				}
				sql_os << "union" << " ";
				sql_os << "select p2.fileId fileId, uniqName2, 'internal' from class_uniqname, raw_package, raw_package p2 ";
				sql_os << "where 1=1 ";
				sql_os << "and class_uniqname.appName = "<< "'" << transfer_map["appName"] << "' ";
				sql_os << "and raw_package.appName = "<< "'" << transfer_map["appName"] << "' ";
				sql_os << "and p2.appName = "<< "'" << transfer_map["appName"] << "' ";
				sql_os << "and raw_package.fileId = class_uniqname.fileId ";
				sql_os << "and p2.content = raw_package.content ";
				if (transfer_map.find("fileId") != transfer_map.end()) {
					sql_os << "and p2.fileId = " << transfer_map["fileId"] << " ";
				}
		}

		//cout << sql_os.str() << endl;

		if (mysql_query(&conn, sql_os.str().data()) == 0) {
			MYSQL_RES *mysql_result = mysql_store_result(&conn);
			long num_row = mysql_num_rows(mysql_result);
			vector <string> strs;
			for (size_t i1 = 0; i1 < num_row; i1++) {
				mysql_row = mysql_fetch_row(mysql_result);
				strs.clear();
				boost::split(strs, mysql_row[col_map["uniqName2"]], boost::is_any_of("."));
				string key = ((string)mysql_row[col_map["fileId"]]) + "_" + strs[strs.size() - 1];
				if (result_map.find(key) == result_map.end()) {
					result_map[key] = vector<unordered_map<string, string>>();
				}

				result_map[key].push_back({
						{"fileId", mysql_row[col_map["fileId"]] },
						{ "uniqName2" , mysql_row[col_map["uniqName2"]] },
						{ "type" , mysql_row[col_map["type"]] }
				});
			}
			mysql_free_result(mysql_result);
		}
		mysql_close(&conn);
	}
}





void TClassUniqNameDao::deleteRecord(unordered_map<string, string> &transfer_map) {
	MYSQL conn;
	MYSQL_ROW mysql_row;
	mysql_init(&conn);

	//if (transfer_map.count("md5") == 0) {
	//	return;
	//}

	if (mysql_real_connect(&conn, host.data(), user.data(), password.data(), db.data(), 0, NULL, CLIENT_FOUND_ROWS)) {

		ostringstream sql_os;


		sql_os << "delete from class_uniqName ";
		sql_os << "where 1=1 ";
		//if (transfer_map.find("md5") != transfer_map.end()) {
		//	sql_os << "and md5 =" << "'" << transfer_map["md5"] << "'" << " ";
		//}
		mysql_query(&conn, sql_os.str().data());

		mysql_close(&conn);
	}

}

