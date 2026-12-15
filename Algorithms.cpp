#include "Algorithms.h"
#include <algorithm>
#include <tuple>
using namespace std;
static bool before(const Course& a,const Course& b,bool start){
 return start ? tie(a.start,a.finish,a.id)<tie(b.start,b.finish,b.id) : tie(a.finish,a.start,a.id)<tie(b.finish,b.start,b.id);
}
static void sortRange(vector<Course>& a,vector<Course>& tmp,size_t l,size_t r,bool start){
 if(r-l<2) return;
 size_t m=l+(r-l)/2; sortRange(a,tmp,l,m,start); sortRange(a,tmp,m,r,start);
 size_t i=l,j=m,k=l;
 while(i<m || j<r){ if(j==r || (i<m && !before(a[j],a[i],start))) tmp[k++]=a[i++]; else tmp[k++]=a[j++]; }
 for(k=l;k<r;++k) a[k]=tmp[k];
}
static void sortBy(vector<Course>& a,bool start){vector<Course> tmp(a.size());sortRange(a,tmp,0,a.size(),start);}
void mergeSort(vector<Course>& a){sortBy(a,false);}
vector<Course> selectCourses(const vector<Course>& a){vector<Course> out;for(const auto& c:a) if(out.empty() || out.back().finish<=c.start) out.push_back(c);return out;}
vector<vector<Course>> allocateClassrooms(const vector<Course>& courses){
 auto a=courses;sortBy(a,true);vector<vector<Course>> rooms;
 for(const auto& c:a){size_t best=rooms.size();for(size_t i=0;i<rooms.size();++i) if(rooms[i].back().finish<=c.start && (best==rooms.size() || rooms[i].back().finish<rooms[best].back().finish)) best=i;
 if(best==rooms.size()) { rooms.push_back({}); } rooms[best].push_back(c); }return rooms;
}
vector<Course> selectCoursesDP(const vector<Course>& a){
 size_t n=a.size();vector<size_t> p(n);vector<long long> dp(n+1);
 for(size_t j=0;j<n;++j){size_t i=j;while(i>0 && a[i-1].finish>a[j].start) --i;p[j]=i;dp[j+1]=max(dp[j],a[j].enrollments+dp[i]);}
 vector<Course> out;for(size_t j=n;j>0;){if(dp[j]==dp[j-1]) --j;else{out.push_back(a[j-1]);j=p[j-1];}}reverse(out.begin(),out.end());return out;
}
static bool overlap(const Course& a,const Course& b){return a.start<b.finish && b.start<a.finish;}
static pair<size_t,long long> subsets(const vector<Course>& a){size_t best=0;long long weight=0;for(size_t mask=0;mask<(size_t(1)<<a.size());++mask){bool ok=true;size_t count=0;long long sum=0;for(size_t i=0;i<a.size();++i) if(mask&(size_t(1)<<i)){++count;sum+=a[i].enrollments;for(size_t j=0;j<i;++j) if((mask&(size_t(1)<<j)) && overlap(a[i],a[j])) ok=false;}if(ok){best=max(best,count);weight=max(weight,sum);}}return {best,weight};}
size_t optimalCountExhaustive(const vector<Course>& a){return subsets(a).first;}
long long optimalEnrollmentsExhaustive(const vector<Course>& a){return subsets(a).second;}
static void partitions(const vector<Course>& a,size_t i,vector<vector<size_t>>& rooms,size_t& best){if(i==a.size()){best=min(best,rooms.size());return;}for(size_t r=0;r<rooms.size();++r){bool ok=true;for(auto j:rooms[r]) if(overlap(a[i],a[j])) ok=false;if(ok){rooms[r].push_back(i);partitions(a,i+1,rooms,best);rooms[r].pop_back();}}rooms.push_back({i});partitions(a,i+1,rooms,best);rooms.pop_back();}
size_t minClassroomsExhaustive(const vector<Course>& a){size_t best=a.size();vector<vector<size_t>> rooms;partitions(a,0,rooms,best);return best;}
