#pragma once
#include "BaseDao.h"
#include <vector>
#include <unordered_map>
#include<boost/algorithm/string.hpp>
#include<boost\shared_ptr.hpp>

using namespace std;



class TClassUniqNameDao :virtual public BaseDao {

public: TClassUniqNameDao();

public: virtual ~TClassUniqNameDao();

private: static boost::shared_ptr<TClassUniqNameDao> instance;

public: static boost::shared_ptr<TClassUniqNameDao> getInstance();

public: void insertList(vector<unordered_map<string, string>> &list);

public: void queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list);

public: void queryImportedType(unordered_map<string, string> &transfer_map, unordered_map<string, vector<unordered_map<string, string>>> &result_map);

public: void queryAllType(unordered_map<string, string> &transfer_map, unordered_map<string, unordered_map<string, string>> &result_set);

public: void queryPublicType(unordered_map<string, string> &transfer_map, unordered_map<string,unordered_map<string, string>> &result_set);

public: void deleteRecord(unordered_map<string, string> &transfer_map);

};

typedef boost::shared_ptr<TClassUniqNameDao> P_TClassUniqNameDao;
