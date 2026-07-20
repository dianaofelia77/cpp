/*
experimente.in 
5 3
1 4
3 0
2 0
experimente.out 
4
3
2

experimente.in 
6 2
4 1
2 5
experimente.out 
4
2

experimente.in 
10 4
2 6
0 3
3 4
3 4
experimente.out 
5
2
2
2
*/
#include <fstream>
#include <set>
#include <utility>
using namespace std;
ifstream fin("experimente.in");
ofstream fout("experimente.out");
struct interval {
    long long lb,ub;
    bool operator==(const interval &other) const {return lb == other.lb && ub == other.ub;};
    bool operator<(const interval &other) const {return make_pair(lb,ub)<make_pair(other.lb,other.ub);};
};
set <interval> intervals;
interval intersection(interval a, interval b) {
    return max(a.lb,b.lb)<=min(a.ub,b.ub) && a.lb!=-1 && b.lb!=-1 ? interval{max(a.lb,b.lb), min(a.ub,b.ub)} : interval{-1,-1};
}
int main() {
    long long N,M;
    fin >> N >> M;
    interval INVALID={-1,-1};
    intervals.insert(interval{0,N-1});
    long long results_counter=N;
    for (int i=0;i<M;i++) {
        long long x,y;
        fin >> x >> y;
        long long lb=(x+results_counter)%N;
        long long ub=(y+results_counter)%N;
        interval U1{}, U2=INVALID;
        if (lb<=ub)
            U1={lb,ub};
        else {
            U1={lb,N-1};
            U2={0,ub};
        }
        interval I{},I1{},I2{};
        
        if (U2==INVALID) { //interval NEREVARSAT
            //it va merge pe primul interval>= {U1.lb,-1}
            auto it=intervals.lower_bound({U1.lb,-1});
            //it vine putin in fata daca anteriorul lui it1, se intersecteaza cu U1
            if (it!=intervals.begin() && prev(it)->ub>=U1.lb)
                --it;
            //sterge toate intervalele din stanga lui it, de la [begin,it)
            for (auto interval=intervals.begin();interval!=it;){
                results_counter-=interval->ub-interval->lb+1;
                interval=intervals.erase(interval);
            }
            
            //daca it exista, face intersectia cu U1, sterge it si adauga intersectia in intervals
            if (it==intervals.end())
                I=INVALID;
            else
            {
                I=intersection(*it,U1);
                if (!(I==INVALID)) {
                    intervals.erase(it);
                    results_counter-=it->ub-it->lb+1;
                    intervals.insert(I);
                    results_counter+=I.ub-I.lb+1;
                }
            }
            
            //it va merge pe primul interval>= {U1.ub+1,-1}
            it=intervals.lower_bound({U1.ub+1,-1});
            //daca intervalul din fata lui it se intersecteaza cu U1, face intersectia, 
            //sterge acest interval si adauga intersectia la intervals
            if (it!=intervals.begin() && prev(it)->lb<=U1.ub)
            {
                I2=*prev(it);
                I=intersection(I2,U1);
                if (!(I==INVALID)) {
                    intervals.erase(I2);
                    results_counter-=I2.ub-I2.lb+1;
                    intervals.insert(I);
                    results_counter+=I.ub-I.lb+1;
            }
            }
            //sterge toate intervalele din dreapta lui it, adica din [it,end)
            for (auto interval=it;interval!=intervals.end();) {
                results_counter-=interval->ub-interval->lb+1;
                interval=intervals.erase(interval);
            }
        }
        else { //interval REVARSAT
            //it1 va merge pe primul interval>= {U1.lb,-1}
            auto it1=intervals.lower_bound({U1.lb,-1});
            //it1 vine putin in fata daca anteriorul lui it1, se intersecteaza cu U1
            while (it1!=intervals.begin() && prev(it1)->ub>=U1.lb)
                --it1;
            
            //face intersectia it1 cu U1 daca it1 exista   
            if (it1!=intervals.end())
                I1 = intersection(*it1,U1);
            else
                I1 = INVALID;
            
            //it2 va merge pe primul interval>= {U2.ub,-1}    
            auto it2=intervals.lower_bound({U2.ub,-1});
            //it2 vine putin in fata daca in fata ar mai putea fi un interval care intersecteaza U2
            while (it2!=intervals.begin() && (it2==intervals.end() || it2->lb>U2.ub))
                --it2;
            if (it2!=intervals.end() && it2->lb>U2.ub)
                it2=intervals.end();
            
            //face intersectia it2 cu U2 daca it2 exista    
            if (it2!=intervals.end())
                I2 = intersection(*it2,U2);
            else
                I2 = INVALID;
                
            //daca it1 exista si e identic cu it2 il sterge si altceva nu mai are de sters intre
            if (it1==it2 && it1!=intervals.end()) {
                results_counter-=it1->ub-it1->lb+1;
                intervals.erase(it1);
            }
            else {
                auto it = intervals.begin();
                if (it2!=intervals.end())
                    it = next(it2);
                //sterge intervalele din (it2, it1) daca it2 exista, altfel de la [begin la it1)
                for (auto interval=it; interval!=it1 && interval!=intervals.end();) {
                    results_counter-=interval->ub-interval->lb+1;
                    interval=intervals.erase(interval);
                }
                
                //sterge intervalul it1 daca exista
                if (it1!=intervals.end()) {
                    results_counter-=it1->ub-it1->lb+1;
                    intervals.erase(it1);
                }
                //sterge intervall it2 daca exista
                if (it2!=intervals.end()) {
                    results_counter-=it2->ub-it2->lb+1;
                    intervals.erase(it2);
                }
            }
            
            //insereaza intersectia I1 in intervals daca I1 exista
            if (!(I1==INVALID)) {
                intervals.insert(I1);
                results_counter+=I1.ub-I1.lb+1;
            }
            
            //insereaza intersectia I2 in intervals daca I2 exista 
            if (!(I2==INVALID)) {
                intervals.insert(I2);
                results_counter+=I2.ub-I2.lb+1;
            }
        }
        fout << results_counter << '\n';
    }
    return 0;
}