#include <limits>
#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
using namespace std;

typedef long long ll;
typedef pair<int, int> pi;
typedef vector<int> vi;
typedef vector<vi> vvi;
typedef vector<pi> vpi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<vll> vvll;
typedef vector<pll> vpll;

#define pb push_back


int main(){
	int t; cin >> t;
	while(t--){
		int n; cin >> n;
		vi a(n); for(int &v : a) cin >> v, v--;
		vvi okseg(n,vi(n,0));
		for(int i = 0; i < n; i++){
			vi seen(n,0);
			int mx = 0, mn = n+1;
			for(int j = i; j < n; j++){
				if(seen[j]) break;
				seen[j]=1;
				mx=max(mx,a[j]);
				mn=min(mn,a[j]);
				if(mx-mn == j-i){
					okseg[mn][mx] = 1;
				}
			}
		}

		int ans = 0;
		for(int i = 0; i < n-1; i++){
			for(int j = i; j < (n+i)/2; j++){
				if(okseg[i][j] && okseg[j+1][j + j - i + 1]){
					ans = max(ans, j-i+1);
				}
			}
		}
		cout << ans << "\n";
	}
}
