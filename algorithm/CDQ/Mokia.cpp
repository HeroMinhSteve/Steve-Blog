#include <bits/stdc++.h>
#define el '\n'
#define FNAME "mokia"
#define allof(x) x.begin(),x.end()
#define mset(x,n) memset(x,(n),sizeof(x))
using namespace std;
const long long MOD = (long long) 1e9 + 7;
template<class X,class Y> bool minimize(X &a,Y b){ if (a>b) {a=b; return true;} return false;}
template<class X,class Y> bool maximize(X &a,Y b){ if (a<b) {a=b; return true;} return false;}

void setup(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    if (fopen(FNAME".inp","r")){
        freopen(FNAME".inp","r",stdin);
        freopen(FNAME".out","w",stdout);
    }
}

template<typename T>
struct FenwickTree{
    int n;
    vector<T> bit;
    FenwickTree(int N = 0){
        n = N;
        if (n > 0){
            bit.resize(n + 1, 0);
        }
    }
    void update(int node,T val){
        while (node <= n){
            bit[node] += val;
            node += (node & -node);
        }
    }
    T getVal(int node){
        T res = T(0);
        while (node > 0){
            res += bit[node];
            node -= (node & -node);
        }
        return res;
    }
    // Into difference BIT
    inline void range(int l, int r, T val){
        update(l, +val);
        if (r+1<=n) update(r+1,-val);
    }
    inline T getRange(int l,int r){
        return getVal(r) - getVal(l-1); 
    }
};

struct Operation{
    int time, type;
    int x, y;
    int delta;
    int ansID, sign;
    Operation(): time(0), type(0), x(0), y(0), delta(0), ansID(0), sign(0) {}
    Operation(int ti, int ty, int x, int y, int d): time(ti), type(ty), x(x), y(y), delta(d) {
        ansID = sign = 0;
    }
    Operation(int ti, int ty, int x, int y, int ID, int s): time(ti), type(ty), x(x), y(y), ansID(ID), sign(s) {
        delta = 0;
    }
    bool operator < (const Operation &other) const {
        return time < other.time;
    }
};

int W;
vector<Operation> op;
int numAnsQuery;

void init(){
    int lmao; cin>>lmao;
    cin>>W;
    int type = -1;
    while (cin>>type and type != 3){
        if (type == 1){
            int x, y, delta; cin>>x>>y>>delta;
            op.emplace_back(op.size(), type, x, y, delta);
        } else {
            int l, t, r, b; cin >> l >> t >> r >> b;
            numAnsQuery++;
            op.emplace_back(op.size(), type, r, b, numAnsQuery, 1);
            op.emplace_back(op.size(), type, l - 1, b, numAnsQuery, -1);
            op.emplace_back(op.size(), type, r, t - 1, numAnsQuery, -1);
            op.emplace_back(op.size(), type, l - 1, t - 1, numAnsQuery, 1);
        }
    }
}

vector<long long> res;
FenwickTree<long long> bit;

void CDQ(int L, int R, vector<Operation> &op, vector<Operation> &tmp){
    if (L == R) return;
    int mid = (L + R) >> 1;
    CDQ(L, mid, op, tmp);
    CDQ(mid + 1, R, op, tmp);

    vector<pair<int, long long>> historia;
    int ptrL = L, ptrR = mid + 1;
    int ptrK = L;
    while (ptrL <= mid and ptrR <= R){
        if (op[ptrL].x <= op[ptrR].x){
            if (op[ptrL].type == 1){
                bit.update(op[ptrL].y, op[ptrL].delta);
                historia.emplace_back(op[ptrL].y, op[ptrL].delta);
            }
            tmp[ptrK++] = op[ptrL++];
        } else{
            if (op[ptrR].type == 2)
                res[op[ptrR].ansID] += bit.getVal(op[ptrR].y) * op[ptrR].sign;
            tmp[ptrK++] = op[ptrR++];
        }
    }
    while (ptrL <= mid) tmp[ptrK++] = op[ptrL++];
    while (ptrR <= R){
        if (op[ptrR].type == 2)
            res[op[ptrR].ansID] += bit.getVal(op[ptrR].y) * op[ptrR].sign;
        tmp[ptrK++] = op[ptrR++];
    }
    for (int i = L; i <= R; i++) op[i] = tmp[i];
    for (const auto &[pos, val] : historia) bit.update(pos, -val);
}

void sol(){
    res.assign(numAnsQuery + 1, 0);
    bit = FenwickTree<long long>(W);
    vector<Operation> tmp(op.size());
    CDQ(0, (int)op.size() - 1, op, tmp);
    for (int i = 1; i <= numAnsQuery; i++) cout<<res[i]<<el;
}

int main(){
    setup();
    init();
    sol();
}
