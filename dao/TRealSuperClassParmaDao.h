#pragma once
#include "BaseDao.h"
#include <vector>
#include <unordered_map>
using namespace std;



class TRealSuperClassParmaDao :virtual public BaseDao {

public: TRealSuperClassParmaDao();

public: virtual ~TRealSuperClassParmaDao();

private: static shared_ptr<TRealSuperClassParmaDao> instance;

public: static shared_ptr<TRealSuperClassParmaDao> getInstance();

public: void insertList(vector<unordered_map<string, string>> &list);

public: void queryList(unordered_map<string, string> &transfer_map, vector<unordered_map<string, string>> &result_list);

public: void deleteRecord(unordered_map<string, string> &transfer_map);

};

typedef std::shared_ptr<TRealSuperClassParmaDao> P_TRealSuperClassParmaDao;
