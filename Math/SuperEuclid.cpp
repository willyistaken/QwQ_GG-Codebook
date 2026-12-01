//0~(n-1)!!!! sum floor((ax+b)/m)
ll semiEuclid(ll a,ll b,ll m,ll n){
  if(a==0) return (b/m)*(n);
  if(a >= m or b >= m) return n*(n-1)/2*(a/m) + n*(b/m) + semiEuclid(a%m,b%m,m,n);
  ll l = (a*(n-1)+b)/m;
  return l*(n-1) - semiEuclid(m,m-b-1,a,l);
}
// min_{0<=x<n} (ax+b)%m: binary search smallest v with cnt(v) > 0,
// cnt(v) = #{x : (ax+b)%m <= v} = n + semiEuclid(a,b,m,n) - semiEuclid(a,b+m-v-1,m,n)
