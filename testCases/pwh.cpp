#pragma once
#include "pwh.h"
#include"../Lalr.h"
#include "../Util/Util.h"
#include "../dao/TCompileFileDao.h"
#include "../dao/ErpClassDao.h"
#include "../dao/ErpMethodDao.h"
#include "../dao/ErpImportDao.h"
#include "../symbols/PrimarySymbolConverter.h"
#include "../RecursiveDescentJava.h"
#include "../symbols/java/ClassListToken.h"
#include "../symbols/java/StatementToken.h"
#include "../symbols/java/StatementListToken.h"
#include "../dao/TRawClassDao.h"
#include "../dao/TRawSpaceDao.h"
#include "../dao/TRawPackageDao.h"
#include "../dao/TRawFileDao.h"
#include "../dao/TClassUniqNameDao.h"
#include "../dao/TRawParmaDao.h"
#include "../dao/TRealParmaDao.h"
#include "../dao/TRawTypeParmaDao.h"
#include "../dao/TRealResultDao.h"
#include "../dao/TRawMethodDao.h"
#include "../dao/TRealSuperClassParmaDao.h"
#include "../dao/TRawSuperClassParmaDao.h"
#include <iostream>
#include <fstream>
#include <algorithm>




using namespace std;
using namespace boost;
pwh::pwh() {}
pwh::~pwh() {}

int startsWith(const string& s, const string& sub) {
	if (sub.length() > s.length()) {
		return 0;
	}
	return s.find(sub) == 0 ? 1 : 0;
}


bool compareRecord(const unordered_map<string,string>& a, const unordered_map<string, string>& b) {
	return atoi(a.at("fileId").c_str()) < atoi(b.at("fileId").c_str());
}


bool compareRecord2(const unordered_map<string, string>& a, const unordered_map<string, string>& b) {
	//return atoi(a.at("fileId").c_str()) < atoi(b.at("fileId").c_str());
	if (a.at("fileId") != b.at("fileId")) {
		return atoi(a.at("fileId").c_str()) < atoi(b.at("fileId").c_str());
	}
	return atoi(a.at("subId").c_str()) < atoi(b.at("subId").c_str());
}



int main1(int argc, char* argv[]) {

	//2 -Lalr文法适配性检测
	//5 Lalr 缓存刷新
	//6 给类起名
	Util::cleanLog();

	int mode =  9;
	//int mode = atoi(argv[1]);
	
	

	if (mode == 2) {
		Lalr lalr;
		//string rule_file0 = "C:\\Users\\Administrator\\Desktop\\代码武器库-总\\万花筒写轮眼\\kaleidoscope-writing-wheel-eye\\resources\\java范本\\R004.txt";

		string rule_file0 = argv[2];
		if (-1 == lalr.init(rule_file0)) {
			return -1;
		}
		else {
			cout << "done" << endl;
		}
	}
	else if (mode == 5) {
		string rule_file0 = argv[2];
		//string rule_file0 = "C:\\Users\\Administrator\\Desktop\\代码武器库-总\\万花筒写轮眼\\kaleidoscope-writing-wheel-eye\\resources\\java范本\\R005.txt";
		cout << "init parser"<< rule_file0 << endl;
		Parser* parser = new Lalr();
		parser->logSwitch = true;
		parser->init(rule_file0);
		cout << "Refresh Completed" << endl;
	}
	else if (mode == 6) {

		string appName = "Tomcat8";
		P_TRawClassDao tRawClassDao = TRawClassDao::getInstance();
		P_TRawSpaceDao tRawSpaceDao = TRawSpaceDao::getInstance();
		P_TRawPackageDao tRawPackageDao = TRawPackageDao::getInstance();
		P_TClassUniqNameDao tClassUniqNameDao = TClassUniqNameDao::getInstance();
		


		unordered_map<string, string> transfer_map;
		

		vector<unordered_map<string, string>> rawClassList;
		transfer_map["appName"] = appName;
		tRawClassDao->queryList(transfer_map, rawClassList);

		vector<unordered_map<string, string>> parentSpaceList;
		transfer_map.clear();
		transfer_map["appName"] = appName;
		tRawSpaceDao->queryList(transfer_map, parentSpaceList);


		vector<unordered_map<string, string>> packageNameList;
		transfer_map.clear();
		transfer_map["appName"] = appName;
		tRawPackageDao->queryList(transfer_map, packageNameList);



		unordered_map<string, string> classNameSet;
		for (auto &e : rawClassList) {
			classNameSet[e["appName"] + "_" + e["fileId"] + "_" + e["subId"]] = e["name"];
		}

		unordered_map<string, string> parentSpaceSet;
		for (auto &e : parentSpaceList) {
			parentSpaceSet[e["appName"] + "_" + e["fileId"] + "_" + e["subId"]] = e["parentId"];
		}

		unordered_map<string, string> packageNameSet;
		for (auto &e : packageNameList) {
			packageNameSet[e["appName"] + "_" + e["fileId"]] = e["content"];
		}


		vector<unordered_map<string, string>> resultList;

		unordered_map<string, string> uniqNameSet;
		

		for (auto &e : rawClassList) {
			string& parentId=parentSpaceSet[e["appName"] + "_" + e["fileId"] + "_" + e["subId"]];

			string str = "";
			if (parentId=="0") {
				str = packageNameSet[e["appName"] + "_" + e["fileId"]];
				if (str == "") {
					str = e["name"];
				}
				else {
					str = str + "." + e["name"];
				}
			}
			else {
				str = uniqNameSet[e["appName"] + "_" + e["fileId"] + "_" + parentId];
				if (str == "") {
					str = e["name"];
				}
				else {
					str = str + "$" + e["name"];
				}
			}





			resultList.push_back(unordered_map<string, string>());
			resultList.back()["appName"] = e["appName"];
			resultList.back()["fileId"] = e["fileId"];
			resultList.back()["subId"] = e["subId"];
			resultList.back()["uniqName"] = str;
			resultList.back()["uniqName2"] = Util::replaceAll(str, "$", ".");
			resultList.back()["package"] = packageNameSet[e["appName"] + "_" + e["fileId"]];
			resultList.back()["unit"] = classNameSet[e["appName"] + "_" + e["fileId"] + "_" + "1"];

			uniqNameSet[e["appName"] + "_" + e["fileId"] + "_" + e["subId"]] = str;

		}

		tClassUniqNameDao->insertList(resultList);


		cout << "dasd" << endl;


	}
	else if (mode == 7) {


		string appName = "Tomcat8";

		P_TRawFileDao tRawFileDao = TRawFileDao::getInstance();
		P_TClassUniqNameDao tClassUniqNameDao = TClassUniqNameDao::getInstance();
		P_TRawParmaDao tRawParmaDao = TRawParmaDao::getInstance();
		P_TRawPackageDao tRawPackageDao = TRawPackageDao::getInstance();
		P_TRealParmaDao tRealParmaDao = TRealParmaDao::getInstance();
		P_TRawSpaceDao tRawSpaceDao = TRawSpaceDao::getInstance();
		P_TRawTypeParmaDao tRawTypeParmaDao = TRawTypeParmaDao::getInstance();
		
		unordered_map<string, string> transfer_map;


		vector<unordered_map<string, string>> rawFileList;
		unordered_map<string,unordered_map<string, string>> allTypes;
		unordered_map<string,unordered_map<string, string>> publicTypes;

		vector<unordered_map<string, string>> allRawPackageList;
		unordered_map<string,vector<unordered_map<string, string>>> allImportedTypes;
		vector<unordered_map<string, string>> allRawParmaList;
		vector<unordered_map<string, string>> allSpaceList;
		vector<unordered_map<string, string>> allTypeParmaList;

		int rawPackageListIndexs[] = { 0,0 };
		//int importedTypeListIndexs[] = { 0,0 };
		int rawParmaListIndexs[] = { 0,0 };
		int rawSpaceListIndexs[] = { 0,0 };

		vector<unordered_map<string, string>> resultList;

		transfer_map["appName"] = appName;
		//transfer_map["fileId"] = "365";
		transfer_map["orderByFileId"] = "fileId";
		
		tRawFileDao->queryList(transfer_map, rawFileList);
		std::sort(rawFileList.begin(), rawFileList.end(), compareRecord);
		tClassUniqNameDao->queryAllType(transfer_map, allTypes);
		tClassUniqNameDao->queryPublicType(transfer_map, publicTypes);
		tClassUniqNameDao->queryImportedType(transfer_map, allImportedTypes);
		tRawParmaDao->queryList(transfer_map, allRawParmaList);
		std::sort(allRawParmaList.begin(), allRawParmaList.end(), compareRecord);
		tRawPackageDao->queryList(transfer_map, allRawPackageList);
		std::sort(allRawPackageList.begin(), allRawPackageList.end(), compareRecord);
		tRawSpaceDao->queryList(transfer_map, allSpaceList);
		std::sort(allSpaceList.begin(), allSpaceList.end(), compareRecord2);
		tRawTypeParmaDao->queryList(transfer_map, allTypeParmaList);
		

		for (auto &e : rawFileList) {
			cout << e["fileId"] << endl;
			transfer_map.clear();
			transfer_map["appName"] = appName;
			transfer_map["fileId"] = e["fileId"];
			
			//tClassUniqNameDao->queryImportedType(transfer_map, allImportedTypeList, importedTypeListIndexs);
			tRawParmaDao->queryList(transfer_map, allRawParmaList, rawParmaListIndexs);
			tRawPackageDao->queryList(transfer_map, allRawPackageList, rawPackageListIndexs);
			string packageName = allRawPackageList[rawPackageListIndexs[0]]["content"];

			//for (auto &e2 : importedTypeList) {
			//	cout << e2["uniqName2"] << endl;
			//}

			for(int i2= rawParmaListIndexs[0];i2< rawParmaListIndexs[1];i2++){
				auto &e2 = allRawParmaList[i2];
				string uniqName2 = "";
				string type = "";
				int dimNum = 0;
					if (e2["resultType"].find(".") == string::npos) {
						string key = e["fileId"] + "_" + e2["resultType"];
						if (publicTypes.count(e2["resultType"])>0) {
								uniqName2 = e2["resultType"];
								type = publicTypes[uniqName2]["type"];
						}


						if (uniqName2 == "") {

							if (allImportedTypes.find(key) != allImportedTypes.end()) {
								uniqName2 = allImportedTypes[key][0]["uniqName2"];
								type = allImportedTypes[key][0]["type"];
							}

						}

					}
					else {
						//cout << "A3" << endl;

						vector <string> strs;
						split(strs, e2["resultType"], is_any_of("."));
						string key = e["fileId"] + "_" + strs[strs.size()-1];
						if (allImportedTypes.find(key) != allImportedTypes.end()) {
							for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
								if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + e2["resultType"])) {
									uniqName2 = allImportedTypes[key][i3]["uniqName2"];
									type = allImportedTypes[key][i3]["type"];
									break;
								}

							}
						}
						
						if (uniqName2 == "") {

							if (allTypes.count(e2["resultType"])) {
								uniqName2 = e2["resultType"];
								type = allTypes[uniqName2]["type"];
							}

						}
						
					}


				
				if (uniqName2=="") {
					if (Util::endsWith(e2["resultType"],"[]")) {
						if (e2["resultType"].find(".") == string::npos) {
							
							vector <string> strs;
							split(strs, e2["resultType"], is_any_of("["));
							string key = e["fileId"] + "_" + strs[0];

							if (publicTypes.count(strs[0]) > 0) {
								uniqName2 = strs[0];
								type = publicTypes[uniqName2]["type"];
							}


							if (uniqName2 == "") {
								if (allImportedTypes.find(key) != allImportedTypes.end()) {
									uniqName2 = allImportedTypes[key][0]["uniqName2"];
									type = allImportedTypes[key][0]["type"];
								}
							}



							if (uniqName2 != "") {
								dimNum = Util::countSubstringOccurrences(e2["resultType"], "[]");
							}
	
						}
						else {
							vector <string> strs;
							split(strs, e2["resultType"], is_any_of("["));
							vector <string> strs2;
							split(strs2, strs[0], is_any_of("."));
							string key = e["fileId"] + "_" + strs2[strs2.size()-1];

								if (allImportedTypes.find(key) != allImportedTypes.end()) {
									for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
										if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + strs[0])) {
											uniqName2 = allImportedTypes[key][i3]["uniqName2"];
											type = allImportedTypes[key][i3]["type"];
											break;
										}
									}
								}




							if (uniqName2 == "") {
								if (allTypes.count(strs[0])) {
									uniqName2 = strs[0];
									type = allTypes[uniqName2]["type"];
								}
							}




							if (uniqName2 != "") {
								dimNum = Util::countSubstringOccurrences(e2["resultType"], "[]");
							}
						}
					}					
					
				}

			//到这里还没匹配成功，就是模版

				if (uniqName2 == "") {

					for (int i4 = 0; i4 < allSpaceList.size(); i4++) {
						if (allSpaceList[i4]["fileId"]== transfer_map["fileId"]) {
							rawSpaceListIndexs[0] = i4;
							break;
						}
					}

					tRawSpaceDao->queryList(transfer_map, allSpaceList, rawSpaceListIndexs);
					set<string> subIdSet;
					
					string presentSubId = e2["subId"];
					while (presentSubId != "0") {
						for (int i4 = rawSpaceListIndexs[0]; i4 < rawSpaceListIndexs[1]; i4++) {
							if (allSpaceList[i4]["subId"]== presentSubId) {
								//if (itFirst) {
								//	temp << presentSubId ;
								//	itFirst = false;
								//}
								//else {
								//	temp <<","<< presentSubId;
								//}
								subIdSet.insert(presentSubId);
								presentSubId=allSpaceList[i4]["parentId"];
								break;
							}
						}
					}

					for (auto &e4 : allTypeParmaList) {
						if (e4["fileId"]==e2["fileId"]&& subIdSet.count(e4["subId"])>0 && e2["resultType"]==e4["name"]) {
							uniqName2 = e4["fileId"]+"#"+ e4["subId"] + "#" + e4["subId2"];
							type = "template";
							break;
						}
					}
				}

				// 带中括号的模版
				if (uniqName2 == "") {
					if (Util::endsWith(e2["resultType"], "[]")) {
						vector <string> strs;
						split(strs, e2["resultType"], is_any_of("["));

						for (int i4 = 0; i4 < allSpaceList.size(); i4++) {
							if (allSpaceList[i4]["fileId"] == transfer_map["fileId"]) {
								rawSpaceListIndexs[0] = i4;
								break;
							}
						}

						tRawSpaceDao->queryList(transfer_map, allSpaceList, rawSpaceListIndexs);
						set<string> subIdSet;

						string presentSubId = e2["subId"];
						while (presentSubId != "0") {
							for (int i4 = rawSpaceListIndexs[0]; i4 < rawSpaceListIndexs[1]; i4++) {
								if (allSpaceList[i4]["subId"] == presentSubId) {
									subIdSet.insert(presentSubId);
									presentSubId = allSpaceList[i4]["parentId"];
									break;
								}
							}
						}


						for (auto &e4 : allTypeParmaList) {
							if (e4["fileId"] == e2["fileId"] && subIdSet.count(e4["subId"]) > 0 && strs[0] == e4["name"]) {
								uniqName2 = e4["fileId"] + "#" + e4["subId"] + "#" + e4["subId2"];
								type = "template";
								dimNum = Util::countSubstringOccurrences(e2["resultType"], "[]");
								break;
							}
						}

					}
				}


				if (uniqName2!="") {
					resultList.push_back(unordered_map<string, string>());
					resultList.back()["appName"] = e2["appName"];
					resultList.back()["fileId"] = e2["fileId"];
					resultList.back()["subId"] = e2["subId"];
					resultList.back()["subId2"] = e2["subId2"];
					resultList.back()["type"] = type;
					resultList.back()["uniqName2"] = uniqName2;
					resultList.back()["dimNum"] =  std::to_string(dimNum);
				}

				if (resultList.size()>500) {
					tRealParmaDao->insertList(resultList);
					resultList.clear();
				}


			}


			rawParmaListIndexs[0] = rawParmaListIndexs[1];
			rawPackageListIndexs[0] = rawPackageListIndexs[1];
		}

		if (resultList.size() > 0) {
			tRealParmaDao->insertList(resultList);
			resultList.clear();
		}

	}
	else if (mode == 8) {
	//有点
	//	classType (内部+外部)
	//没点 
	//	int
	//	classType


	string appName = "Tomcat8";

	P_TRawFileDao tRawFileDao = TRawFileDao::getInstance();
	P_TClassUniqNameDao tClassUniqNameDao = TClassUniqNameDao::getInstance();
	P_TRawMethodDao tRawMethodDao = TRawMethodDao::getInstance();
	P_TRawPackageDao tRawPackageDao = TRawPackageDao::getInstance();
	P_TRealResultDao tRealResultDao = TRealResultDao::getInstance();
	P_TRawSpaceDao tRawSpaceDao = TRawSpaceDao::getInstance();
	P_TRawTypeParmaDao tRawTypeParmaDao = TRawTypeParmaDao::getInstance();

	unordered_map<string, string> transfer_map;


	vector<unordered_map<string, string>> rawFileList;
	unordered_map<string,unordered_map<string, string>> allTypes;
	unordered_map<string,unordered_map<string, string>> publicTypes;

	vector<unordered_map<string, string>> allRawPackageList;
	unordered_map<string, vector<unordered_map<string, string>>> allImportedTypes;
	vector<unordered_map<string, string>> allRawMethodList;
	vector<unordered_map<string, string>> allSpaceList;
	vector<unordered_map<string, string>> allTypeParmaList;

	int rawPackageListIndexs[] = { 0,0 };
	int importedTypeListIndexs[] = { 0,0 };
	int rawMethodListIndexs[] = { 0,0 };
	int rawSpaceListIndexs[] = { 0,0 };

	vector<unordered_map<string, string>> resultList;

	transfer_map["appName"] = appName;
	//transfer_map["fileId"] = "956";
	transfer_map["orderByFileId"] = "fileId";

	tRawFileDao->queryList(transfer_map, rawFileList);
	std::sort(rawFileList.begin(), rawFileList.end(), compareRecord);
	tClassUniqNameDao->queryAllType(transfer_map, allTypes);
	tClassUniqNameDao->queryPublicType(transfer_map, publicTypes);
	tClassUniqNameDao->queryImportedType(transfer_map, allImportedTypes);
	tRawMethodDao->queryList(transfer_map, allRawMethodList);
	std::sort(allRawMethodList.begin(), allRawMethodList.end(), compareRecord);
	tRawPackageDao->queryList(transfer_map, allRawPackageList);
	std::sort(allRawPackageList.begin(), allRawPackageList.end(), compareRecord);
	tRawSpaceDao->queryList(transfer_map, allSpaceList);
	std::sort(allSpaceList.begin(), allSpaceList.end(), compareRecord2);
	tRawTypeParmaDao->queryList(transfer_map, allTypeParmaList);


		for (auto &e : rawFileList) {
			cout << e["fileId"] << endl;
			transfer_map.clear();
			transfer_map["appName"] = appName;
			transfer_map["fileId"] = e["fileId"];

			tRawMethodDao->queryList(transfer_map, allRawMethodList, rawMethodListIndexs);
			tRawPackageDao->queryList(transfer_map, allRawPackageList, rawPackageListIndexs);
			string packageName = allRawPackageList[rawPackageListIndexs[0]]["content"];



		for (int i2 = rawMethodListIndexs[0]; i2 < rawMethodListIndexs[1]; i2++) {
			auto &e2 = allRawMethodList[i2];
			string uniqName2 = "";
			string type = "";
			int dimNum = 0;

			if (e2["resultType"]=="") {
				continue;
			}

			if (e2["resultType"].find(".") == string::npos) {

				string key = e["fileId"] + "_" + e2["resultType"];

				if (publicTypes.count(e2["resultType"]) > 0) {
					uniqName2 = e2["resultType"];
					type = publicTypes[uniqName2]["type"];
				}



				if (uniqName2 == "") {
					if (allImportedTypes.find(key) != allImportedTypes.end()) {
						for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
							if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + e2["resultType"])) {
								uniqName2 = allImportedTypes[key][i3]["uniqName2"];
								type = allImportedTypes[key][i3]["type"];
								break;
							}

						}
					}
				}



			}
			else {
				//cout << "A3" << endl;

				vector <string> strs;
				split(strs, e2["resultType"], is_any_of("."));
				string key = e["fileId"] + "_" + strs[strs.size()-1];

				if (allImportedTypes.find(key) != allImportedTypes.end()) {
					for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
						if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + e2["resultType"])) {
							uniqName2 = allImportedTypes[key][i3]["uniqName2"];
							type = allImportedTypes[key][i3]["type"];
							break;
						}
					}
				}




				if (uniqName2 == "") {
					if (allTypes.count(e2["resultType"])>0) {
						uniqName2 = e2["resultType"];
						type = allTypes[uniqName2]["type"];
					}
				}

			}


			if (uniqName2 == "") {
				if (Util::endsWith(e2["resultType"], "[]")) {
					if (e2["resultType"].find(".") == string::npos) {
						vector <string> strs;
						vector <string> strs2;
						split(strs, e2["resultType"], is_any_of("["));
						string key = e["fileId"] + "_" + strs[0];

						if (publicTypes.count(strs[0]) > 0) {
							uniqName2 = strs[0];
							type = publicTypes[uniqName2]["type"];
						}

						if (uniqName2 == "") {
							if (allImportedTypes.find(key) != allImportedTypes.end()) {
								for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
									if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + strs[0])) {
										uniqName2 = allImportedTypes[key][i3]["uniqName2"];
										type = allImportedTypes[key][i3]["type"];
										break;
									}
								}
							}
						}




						if (uniqName2 != "") {
							dimNum = Util::countSubstringOccurrences(e2["resultType"], "[]");
						}

					}
					else {
						vector <string> strs;
						vector <string> strs2;
						split(strs, e2["resultType"], is_any_of("["));
						split(strs2, strs[0], is_any_of("."));
						string key = e["fileId"] + "_" + strs2[strs2.size() - 1];

						if (allImportedTypes.find(key) != allImportedTypes.end()) {
							for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
								if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + strs[0])) {
									uniqName2 = allImportedTypes[key][i3]["uniqName2"];
									type = allImportedTypes[key][i3]["type"];
									break;
								}
							}
						}

						if (uniqName2 == "") {
							if (allTypes.count(strs[0]) > 0) {
								uniqName2 = strs[0];
								type = allTypes[uniqName2]["type"];
							}
						}


						if (uniqName2 != "") {
							dimNum = Util::countSubstringOccurrences(e2["resultType"], "[]");
						}
					}
				}

			}

			//到这里还没匹配成功，就是模版

			if (uniqName2 == "") {

				for (int i4 = 0; i4 < allSpaceList.size(); i4++) {
					if (allSpaceList[i4]["fileId"] == transfer_map["fileId"]) {
						rawSpaceListIndexs[0] = i4;
						break;
					}
				}

				tRawSpaceDao->queryList(transfer_map, allSpaceList, rawSpaceListIndexs);
				set<string> subIdSet;

				string presentSubId = e2["subId"];
				while (presentSubId != "0") {
					for (int i4 = rawSpaceListIndexs[0]; i4 < rawSpaceListIndexs[1]; i4++) {
						if (allSpaceList[i4]["subId"] == presentSubId) {
							//if (itFirst) {
							//	temp << presentSubId ;
							//	itFirst = false;
							//}
							//else {
							//	temp <<","<< presentSubId;
							//}
							subIdSet.insert(presentSubId);
							presentSubId = allSpaceList[i4]["parentId"];
							break;
						}
					}
				}

				for (auto &e4 : allTypeParmaList) {
					if (e4["fileId"] == e2["fileId"] && subIdSet.count(e4["subId"]) > 0 && e2["resultType"] == e4["name"]) {
						uniqName2 = e4["fileId"] + "#" + e4["subId"] + "#" + e4["subId2"];
						type = "template";
						break;
					}
				}
			}

			// 带中括号的模版
			if (uniqName2 == "") {
				if (Util::endsWith(e2["resultType"], "[]")) {
					vector <string> strs;
					split(strs, e2["resultType"], is_any_of("["));

					for (int i4 = 0; i4 < allSpaceList.size(); i4++) {
						if (allSpaceList[i4]["fileId"] == transfer_map["fileId"]) {
							rawSpaceListIndexs[0] = i4;
							break;
						}
					}

					tRawSpaceDao->queryList(transfer_map, allSpaceList, rawSpaceListIndexs);
					set<string> subIdSet;

					string presentSubId = e2["subId"];
					while (presentSubId != "0") {
						for (int i4 = rawSpaceListIndexs[0]; i4 < rawSpaceListIndexs[1]; i4++) {
							if (allSpaceList[i4]["subId"] == presentSubId) {
								subIdSet.insert(presentSubId);
								presentSubId = allSpaceList[i4]["parentId"];
								break;
							}
						}
					}


					for (auto &e4 : allTypeParmaList) {
						if (e4["fileId"] == e2["fileId"] && subIdSet.count(e4["subId"]) > 0 && strs[0] == e4["name"]) {
							uniqName2 = e4["fileId"] + "#" + e4["subId"] + "#" + e4["subId2"];
							type = "template";
							dimNum = Util::countSubstringOccurrences(e2["resultType"], "[]");
							break;
						}
					}

				}
			}


			if (uniqName2 != "") {
				resultList.push_back(unordered_map<string, string>());
				resultList.back()["appName"] = e2["appName"];
				resultList.back()["fileId"] = e2["fileId"];
				resultList.back()["subId"] = e2["subId"];
				resultList.back()["type"] = type;
				resultList.back()["uniqName2"] = uniqName2;
				resultList.back()["dimNum"] = std::to_string(dimNum);
			}

			if (resultList.size() > 500) {
				tRealResultDao->insertList(resultList);
				resultList.clear();
			}
			 

		}

			importedTypeListIndexs[0] = importedTypeListIndexs[1];
			rawMethodListIndexs[0] = rawMethodListIndexs[1];
			rawPackageListIndexs[0] = rawPackageListIndexs[1];
		}

		if (resultList.size() > 0) {
			tRealResultDao->insertList(resultList);
			resultList.clear();
		}

	}else if (mode == 9) {
		string appName = "Tomcat8";

		P_TRawFileDao tRawFileDao = TRawFileDao::getInstance();
		P_TClassUniqNameDao tClassUniqNameDao = TClassUniqNameDao::getInstance();

		P_TRawSuperClassParmaDao tRawSuperClassParmaDao = TRawSuperClassParmaDao::getInstance();
		P_TRealSuperClassParmaDao tRealSuperClassParmaDao = TRealSuperClassParmaDao::getInstance();

		unordered_map<string, string> transfer_map;

		vector<unordered_map<string, string>> rawFileList;
		unordered_map<string, unordered_map<string, string>> allTypes;

		unordered_map<string, vector<unordered_map<string, string>>> allImportedTypes;
		vector<unordered_map<string, string>> allRawSuperClassParmaList;

		unordered_map<string, unordered_map<string, string>> publicTypes;
		

		int importedTypeListIndexs[] = { 0,0 };
		int rawSuperClassParmaIndexs[] = { 0,0 };

		vector<unordered_map<string, string>> resultList;

		transfer_map["appName"] = appName;
		//transfer_map["fileId"] = "1095";


		tRawFileDao->queryList(transfer_map, rawFileList);
		std::sort(rawFileList.begin(), rawFileList.end(), compareRecord);
		tClassUniqNameDao->queryAllType(transfer_map, allTypes);
		tClassUniqNameDao->queryImportedType(transfer_map, allImportedTypes);
		tClassUniqNameDao->queryPublicType(transfer_map, publicTypes);
		tRawSuperClassParmaDao->queryList(transfer_map, allRawSuperClassParmaList);
		std::sort(allRawSuperClassParmaList.begin(), allRawSuperClassParmaList.end(), compareRecord);
		


		int scIndex = 0;
		for (auto &e : rawFileList) {
			cout << e["fileId"] << endl;

			if (scIndex>= allRawSuperClassParmaList.size()) {
				break;
			}

			if (e["fileId"] != allRawSuperClassParmaList[scIndex]["fileId"]) {
				continue;
			}
			rawSuperClassParmaIndexs[0] = scIndex;

			transfer_map.clear();
			transfer_map["appName"] = appName;
			transfer_map["fileId"] = e["fileId"];

			tRawSuperClassParmaDao->queryList(transfer_map, allRawSuperClassParmaList, rawSuperClassParmaIndexs);

			
			for (int i2 = rawSuperClassParmaIndexs[0]; i2 < rawSuperClassParmaIndexs[1]; i2++) {
				auto &e2 = allRawSuperClassParmaList[i2];
				string uniqName2 = "";
				string type = "";

				if (e2["name"].find(".") == string::npos) {

					string key = e["fileId"] + "_" + e2["name"];


					if (uniqName2 == "") {
						if (allImportedTypes.find(key) != allImportedTypes.end()) {
							for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
								if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + e2["name"])) {
									uniqName2 = allImportedTypes[key][i3]["uniqName2"];
									type = allImportedTypes[key][i3]["type"];
									break;
								}

							}
						}
					}

					if (uniqName2 == "") {
						if (publicTypes.count(e2["name"]) > 0) {
							uniqName2 = e2["name"];
							type = publicTypes[uniqName2]["type"];
						}
					}

				}
				else {

					vector <string> strs;
					split(strs, e2["name"], is_any_of("."));
					string key = e["fileId"] + "_" + strs[strs.size() - 1];

					if (allImportedTypes.find(key) != allImportedTypes.end()) {
						for (int i3 = 0; i3 < allImportedTypes[key].size(); i3++) {
							if (Util::endsWith(allImportedTypes[key][i3]["uniqName2"], "." + e2["name"])) {
								uniqName2 = allImportedTypes[key][i3]["uniqName2"];
								type = allImportedTypes[key][i3]["type"];
								break;
							}
						}
					}


					if (uniqName2 == "") {

						if (allTypes.count(e2["name"])) {
							uniqName2 = e2["name"];
							type = allTypes[uniqName2]["type"];
						}

					}

				}




				if (uniqName2 != "") {
					resultList.push_back(unordered_map<string, string>());
					resultList.back()["appName"] = e2["appName"];
					resultList.back()["fileId"] = e2["fileId"];
					resultList.back()["subId"] = e2["subId"];
					resultList.back()["subId2"] = e2["subId2"];
					resultList.back()["type"] = type;
					resultList.back()["uniqName2"] = uniqName2;

				}




				if (resultList.size() > 500) {
					tRealSuperClassParmaDao->insertList(resultList);
					resultList.clear();
				}
				scIndex = rawSuperClassParmaIndexs[1];
			}
			
		}

		if (resultList.size() > 0) {
			tRealSuperClassParmaDao->insertList(resultList);
			resultList.clear();
		}
	}
}

