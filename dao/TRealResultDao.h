#pragma once
#include "BaseDao.h"
#include <vector>
#include <unordered_map>
using namespace std;



class TRealResultDao :virtual public BaseDao {

public: TRealResultDao();

public: virtual ~TRealResultDao();

private: static shared_ptr<TRealResultDao> instance;

public: static shared_ptr<TRealResultDao> getInstance();

public: void insertList(vector<unordered_map<string, string>> &list);

public: void queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list);

public: void deleteRecord(unordered_map<string, string> &transfer_map);

};

typedef std::shared_ptr<TRealResultDao> P_TRealResultDao;
