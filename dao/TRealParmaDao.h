#pragma once
#include "BaseDao.h"
#include <vector>
#include <unordered_map>
using namespace std;



class TRealParmaDao :virtual public BaseDao {

public: TRealParmaDao();

public: virtual ~TRealParmaDao();

private: static shared_ptr<TRealParmaDao> instance;

public: static shared_ptr<TRealParmaDao> getInstance();

public: void insertList(vector<unordered_map<string, string>> &list);

public: void queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list);

public: void deleteRecord(unordered_map<string, string> &transfer_map);

};

typedef std::shared_ptr<TRealParmaDao> P_TRealParmaDao;
