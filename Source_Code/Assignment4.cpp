#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;
const int RR=69, M=15, V=7, INF=1000000000;
string keys[10]={"Home of Muhammad Reyan Maqsood","Iqbal Manzil","Sialkot Clock Tower","Holy Trinity Cathedral","Murray College","Sialkot Fort","Jinnah Stadium","Fatima Jinnah Garrison Park","Sialkot Junction Railway Station","The Mall of Sialkot"};
const char* loc[V]={"Iqbal Manzil","Sialkot Clock Tower","Murray College","Jinnah Stadium","Sialkot Fort","Sialkot Railway Station","Sialkot International Airport"};
int sumASCII(string s){int x=0;for(char c:s)x+=(unsigned char)c;return x;}
int hashKey(string s){return (sumASCII(s)+RR)%M;}

// Separate chaining
struct HNode{string s;HNode* next;HNode(string x):s(x),next(NULL){}};
class Chain{
 HNode* a[M];int n;
public:
 Chain():n(0){for(int i=0;i<M;i++)a[i]=NULL;}
 void insert(string s){int h=hashKey(s);HNode*p=new HNode(s);p->next=a[h];a[h]=p;n++;cout<<"Inserted "<<s<<" at "<<h<<"\n";}
 bool search(string s){for(HNode*p=a[hashKey(s)];p;p=p->next)if(p->s==s)return true;return false;}
 bool erase(string s){int h=hashKey(s);HNode*p=a[h],*q=NULL;while(p){if(p->s==s){if(q)q->next=p->next;else a[h]=p->next;delete p;n--;return true;}q=p;p=p->next;}return false;}
 void display(){for(int i=0;i<M;i++){cout<<i<<": ";for(HNode*p=a[i];p;p=p->next)cout<<"["<<p->s<<"] -> ";cout<<"NULL\n";}}
 void load(){cout<<"Load factor "<<n<<"/"<<M<<" = "<<(double)n/M<<"\n";}
 ~Chain(){for(int i=0;i<M;i++)while(a[i]){HNode*p=a[i];a[i]=p->next;delete p;}}
};
// Linear probing
class Linear{
 string a[M];bool used[M];int collisions;
public:
 Linear():collisions(0){for(int i=0;i<M;i++)used[i]=false;}
 void insert(string s){int h=hashKey(s),p=h,c=0;while(used[p]&&c<M){collisions++;c++;p=(p+1)%M;}if(c==M){cout<<"Full\n";return;}a[p]=s;used[p]=true;cout<<s<<" home="<<h<<" final="<<p<<" probes="<<c<<"\n";}
 void display(){for(int i=0;i<M;i++)cout<<i<<": "<<(used[i]?a[i]:"EMPTY")<<"\n";cout<<"Collisions="<<collisions<<"\n";}
};
// BST
struct Node{int x;Node*l,*r;Node(int k):x(k),l(NULL),r(NULL){}};
class BST{
 Node*root;
 Node*put(Node*p,int x){if(!p)return new Node(x);if(x<p->x)p->l=put(p->l,x);else if(x>p->x)p->r=put(p->r,x);return p;}
 Node*mn(Node*p){while(p&&p->l)p=p->l;return p;}
 Node*del(Node*p,int x){if(!p)return NULL;if(x<p->x)p->l=del(p->l,x);else if(x>p->x)p->r=del(p->r,x);else{if(!p->l){Node*q=p->r;delete p;return q;}if(!p->r){Node*q=p->l;delete p;return q;}Node*q=mn(p->r);p->x=q->x;p->r=del(p->r,q->x);}return p;}
 void in(Node*p){if(p){in(p->l);cout<<p->x<<" ";in(p->r);}}
 void pre(Node*p){if(p){cout<<p->x<<" ";pre(p->l);pre(p->r);}}
 void post(Node*p){if(p){post(p->l);post(p->r);cout<<p->x<<" ";}}
 int ht(Node*p){if(!p)return -1;int a=ht(p->l),b=ht(p->r);return 1+(a>b?a:b);}
 void show(Node*p,int d){if(p){show(p->r,d+1);for(int i=0;i<d;i++)cout<<"   ";cout<<p->x<<"\n";show(p->l,d+1);}}
 void clear(Node*p){if(p){clear(p->l);clear(p->r);delete p;}}
public:
 BST():root(NULL){} void insert(int x){root=put(root,x);}
 bool search(int x){Node*p=root;while(p){if(p->x==x)return true;p=x<p->x?p->l:p->r;}return false;}
 void deleteRoot(){if(root)root=del(root,root->x);}
 void report(){show(root,0);cout<<"Inorder: ";in(root);cout<<"\nPreorder: ";pre(root);cout<<"\nPostorder: ";post(root);cout<<"\nHeight(edges)="<<ht(root)<<"\n";Node*p=root;while(p->l)p=p->l;cout<<"Min="<<p->x<<" ";p=root;while(p->r)p=p->r;cout<<"Max="<<p->x<<"\n";}
 ~BST(){clear(root);}
};
// Weighted undirected graph
struct Edge{int v,w;};struct Adj{Edge e[7];int n;Adj():n(0){}};Adj g[V];
void road(int a,int b,int w){g[a].e[g[a].n++]={b,w};g[b].e[g[b].n++]={a,w};}
void build(){road(0,1,2);road(0,2,3);road(1,2,2);road(1,3,4);road(2,3,2);road(2,4,3);road(3,4,2);road(3,5,5);road(4,5,4);road(5,6,16);road(4,6,18);}
void bfs(int s){bool seen[V]={};int q[V],f=0,r=0;seen[s]=true;q[r++]=s;cout<<"BFS: ";while(f<r){int u=q[f++];cout<<u<<" ";for(int i=0;i<g[u].n;i++){int v=g[u].e[i].v;if(!seen[v])seen[v]=true,q[r++]=v;}}cout<<"\n";}
void dfsRec(int u,bool seen[]){seen[u]=true;cout<<u<<" ";for(int i=0;i<g[u].n;i++){int v=g[u].e[i].v;if(!seen[v])dfsRec(v,seen);}}
void dfs(int s){bool seen[V]={};cout<<"DFS: ";dfsRec(s,seen);cout<<"\n";}
struct Item{int v,d;};
class Heap{
 Item a[256];int n;
 bool less(Item x,Item y){return x.d<y.d||(x.d==y.d&&x.v<y.v);}
public:
 Heap():n(0){}bool empty(){return n==0;}
 void show(string op){cout<<op<<" heap: ";for(int i=0;i<n;i++)cout<<"("<<a[i].v<<","<<a[i].d<<") ";cout<<"\n";}
 void push(int v,int d){int i=n++;a[i]={v,d};while(i){int p=(i-1)/2;if(!less(a[i],a[p]))break;Item t=a[i];a[i]=a[p];a[p]=t;i=p;}show("insert");}
 Item pop(){Item z=a[0];a[0]=a[--n];int i=0;while(1){int l=2*i+1,r=l+1,b=i;if(l<n&&less(a[l],a[b]))b=l;if(r<n&&less(a[r],a[b]))b=r;if(b==i)break;Item t=a[i];a[i]=a[b];a[b]=t;i=b;}show("extractMin");return z;}
};
void dijkstra(int s,int target){int d[V],par[V];for(int i=0;i<V;i++)d[i]=INF,par[i]=-1;Heap h;d[s]=0;h.push(s,0);while(!h.empty()){Item x=h.pop();int u=x.v;if(x.d!=d[u])continue;for(int i=0;i<g[u].n;i++){int v=g[u].e[i].v,w=g[u].e[i].w;if(d[u]+w<d[v])d[v]=d[u]+w,par[v]=u,h.push(v,d[v]);}}
 cout<<"Distances from "<<s<<":\n";for(int i=0;i<V;i++)cout<<i<<" "<<loc[i]<<": "<<(d[i]==INF?-1:d[i])<<" km\n";
 int p[V],n=0;for(int x=target;x!=-1&&n<V;x=par[x])p[n++]=x;cout<<"Path "<<s<<" to "<<target<<": ";if(p[n-1]!=s)cout<<"unreachable\n";else{for(int i=n-1;i>=0;i--)cout<<p[i]<<(i?" -> ":"");cout<<"\nDistance="<<d[target]<<" km\n";}
}
// Kahn topological sort with manual array queue
const int C=6;const char* course[C]={"Programming Fundamentals","OOP","Data Structures","Algorithms","Database Systems","Software Engineering"};int dep[C][C];
bool topo(){int in[C]={};for(int i=0;i<C;i++)for(int j=0;j<C;j++)if(dep[i][j])in[j]++;int q[C],f=0,r=0,done=0,ord[C];for(int i=0;i<C;i++)if(!in[i])q[r++]=i;while(f<r){int u=q[f++];ord[done++]=u;for(int v=0;v<C;v++)if(dep[u][v]&&!--in[v])q[r++]=v;}if(done<C){cout<<"Cycle detected; processed "<<done<<" of "<<C<<"\n";return false;}cout<<"Topological order: ";for(int i=0;i<C;i++)cout<<course[ord[i]]<<(i==C-1?"\n":" -> ");return true;}
int main(){
 time_t now=time(NULL);cout<<"================================================\nDATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 4\nStudent: Muhammad Reyan Maqsood\nRoll: F24-0969 | Section: A\nDate/time: "<<ctime(&now)<<"================================================\n";
 cout<<"RR=69 T=6 U=9 | m=15 | hash=(ASCII+69)%15 | start=6 | destination=2\n";
 cout<<"\nPART 1 HASHING\n";for(int i=0;i<10;i++)cout<<keys[i]<<" | ASCII="<<sumASCII(keys[i])<<" | h="<<hashKey(keys[i])<<"\n";
 Chain c;for(int i=0;i<10;i++)c.insert(keys[i]);c.display();cout<<"Search Iqbal Manzil "<<c.search("Iqbal Manzil")<<"\nSearch Sialkot Airport "<<c.search("Sialkot Airport")<<"\n";c.load();cout<<"Delete Sialkot Fort "<<c.erase("Sialkot Fort")<<"\n";c.display();c.load();
 Linear l;for(int i=0;i<10;i++)l.insert(keys[i]);l.display();
 cout<<"\nPART 2 BST\n";int k[10];BST t;for(int i=0;i<10;i++){k[i]=(69+13*i)%100;cout<<k[i]<<" ";t.insert(k[i]);}cout<<"\nOriginal BST:\n";t.report();cout<<"Search key_5="<<k[5]<<": "<<t.search(k[5])<<"\nDelete root key_0="<<k[0]<<"\n";t.deleteRoot();t.report();
 cout<<"\nPART 3 GRAPH (sample weights; verify via Google Maps)\n";build();for(int i=0;i<V;i++){cout<<i<<" "<<loc[i]<<": ";for(int j=0;j<g[i].n;j++)cout<<g[i].e[j].v<<"("<<g[i].e[j].w<<"km) ";cout<<"\n";}bfs(6);dfs(6);
 cout<<"\nPART 4 DIJKSTRA + OWN MIN-HEAP\n";dijkstra(6,2);
 cout<<"\nPART 5 TOPOLOGICAL SORT\n";dep[0][1]=dep[0][2]=dep[1][2]=dep[2][3]=dep[2][4]=dep[3][5]=dep[4][5]=1;topo();dep[1][0]=1;topo();
 cout<<"PROGRAM FINISHED\n";return 0;
}
