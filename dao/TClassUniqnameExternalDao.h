#pragma once
#include "BaseDao.h"
#include <vector>
#include <unordered_map>
using namespace std;



class TClassUniqnameExternalDao :virtual public BaseDao {

public: TClassUniqnameExternalDao();

public: virtual ~TClassUniqnameExternalDao();

private: static shared_ptr<TClassUniqnameExternalDao> instance;

public: static shared_ptr<TClassUniqnameExternalDao> getInstance();

public: void insertList(vector<unordered_map<string, string>> &list);

public: void queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list);

public: void deleteRecord(unordered_map<string, string> &transfer_map);

};

typedef std::shared_ptr<TClassUniqnameExternalDao> P_TClassUniqnameExternalDao;
