#include "Algorithms.h"
#include <iostream>
using namespace std;
static void print(const Course& c){cout<<c.id<<' '<<c.start<<' '<<c.finish<<' '<<c.enrollments<<'\n';}
static void selected(const char* title,const vector<Course>& a){long long sum=0;for(auto& c:a)sum+=c.enrollments;cout<<title<<'\n'<<a.size()<<' '<<sum<<'\n';for(auto& c:a)print(c);}
int main(){size_t n;if(!(cin>>n))return 0;vector<Course> a(n);for(auto& c:a)cin>>c.id>>c.start>>c.finish>>c.enrollments;auto sorted=a;mergeSort(sorted);auto count=selectCourses(sorted);auto rooms=allocateClassrooms(a);auto dp=selectCoursesDP(sorted);selected("COUNT",count);cout<<"ROOMS\n"<<rooms.size()<<'\n';for(size_t i=0;i<rooms.size();++i)for(auto& c:rooms[i]){cout<<i+1<<' ';print(c);}selected("ENROLLMENTS",dp);}
