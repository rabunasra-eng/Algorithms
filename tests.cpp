#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"
#include <set>
#include <random>
#include <tuple>
using namespace std;
static long long sum(const vector<Course>& a){long long s=0;for(auto& c:a)s+=c.enrollments;return s;}
static void valid(const vector<Course>& a,const vector<Course>& input,set<string>& ids){for(size_t i=0;i<a.size();++i){auto& c=a[i];bool found=false;for(auto& x:input)if(tie(c.id,c.start,c.finish,c.enrollments)==tie(x.id,x.start,x.finish,x.enrollments))found=true;CHECK(found);CHECK(ids.insert(c.id).second);if(i)CHECK(a[i-1].finish<=c.start);}}
static void verify(const vector<Course>& input){auto a=input;mergeSort(a);for(size_t i=1;i<a.size();++i){bool ordered=tie(a[i-1].finish,a[i-1].start,a[i-1].id)<tie(a[i].finish,a[i].start,a[i].id);CHECK(ordered);}auto c=selectCourses(a),d=selectCoursesDP(a);auto r=allocateClassrooms(input);set<string> ids;valid(c,input,ids);ids.clear();valid(d,input,ids);ids.clear();for(auto& room:r){CHECK_FALSE(room.empty());valid(room,input,ids);}CHECK(ids.size()==input.size());if(input.size()<=5){CHECK(c.size()==optimalCountExhaustive(input));CHECK(sum(d)==optimalEnrollmentsExhaustive(input));CHECK(r.size()==minClassroomsExhaustive(input));}}
TEST_CASE("Fixed edge cases") {verify({});verify({{"A",0,5,1}});verify({{"A",540,600,4},{"B",600,660,4},{"C",540,660,11}});verify({{"B",540,600,5},{"A",540,600,5},{"C",600,660,2}});verify({{"C",0,10,4},{"B",1,10,2},{"A",2,10,3}});verify({{"A",0,5,3000000000LL},{"B",5,10,3000000000LL}});}
TEST_CASE("Nonadjacent predecessor") {vector<Course> a={{"A",0,3,8},{"B",1,5,2},{"C",3,7,9}};verify(a);mergeSort(a);auto d=selectCoursesDP(a);CHECK(sum(d)==17);REQUIRE(d.size()==2);CHECK(d[0].id=="A");CHECK(d[1].id=="C");}
TEST_CASE("Deterministic ties and room reuse") {vector<Course> a={{"B",0,5,5},{"A",0,5,5},{"C",5,8,2}};auto r=allocateClassrooms(a);REQUIRE(r.size()==2);REQUIRE(r[0].size()==2);CHECK(r[0][0].id=="A");CHECK(r[0][1].id=="C");mergeSort(a);auto d=selectCoursesDP(a);REQUIRE(d.size()==2);CHECK(d[0].id=="A");}
TEST_CASE("Seeded random inputs") {mt19937 gen(42);for(int t=0;t<210;++t){vector<Course> a;int n=t<200?t%6:20;for(int i=0;i<n;++i){int s=gen()%20;int f=s+1+gen()%10;a.push_back({to_string(i),s,f,1+static_cast<long long>(gen()%30)});}verify(a);}}
