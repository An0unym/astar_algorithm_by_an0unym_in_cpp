#include<iostream>
#include<vector>
#include<math.h>
#include<algorithm>

using namespace std;

struct cords{
    int x;
    int y;
};

int xsize, ysize;

vector<vector<int>> mapa;

double euclidean(cords p1, cords p2){
    return sqrt(pow(p2.x-p1.x,2) + pow(p2.y-p1.y,2));
}

double h(cords pos, cords end){
    return euclidean(pos,end);
}

bool same(cords a, cords b){
    return a.x==b.x && a.y==b.y;
}

bool ifnotwall(int x,int y){
    return mapa[x][y]==0;
}

vector<cords> surroundings(cords pos){
    vector<cords> s;

    for(int dx=-1; dx<=1; dx++){
        for(int dy=-1; dy<=1; dy++){
            if(dx==0 && dy==0) continue;

            int nx = pos.x + dx;
            int ny = pos.y + dy;

            if(nx>=0 && ny>=0 && nx<xsize && ny<ysize && ifnotwall(nx,ny))
                s.push_back({nx,ny});
        }
    }
    return s;
}

struct node{
    cords pos;
    double g;
    double f;
    int parent;
};

bool inClosed(vector<node> &closed, cords p){
    for(auto &n : closed)
        if(same(n.pos,p)) return true;
    return false;
}

int lowest_f(vector<node> &open){
    int best=0;
    for(int i=1;i<open.size();i++)
        if(open[i].f < open[best].f)
            best=i;
    return best;
}

vector<cords> reconstruct(vector<node> &closed, node current){
    vector<cords> path;
    path.push_back(current.pos);

    int parent = current.parent;

    while(parent != -1){
        path.push_back(closed[parent].pos);
        parent = closed[parent].parent;
    }

    reverse(path.begin(),path.end());
    return path;
}

vector<cords> astar(cords start, cords end){

    vector<node> open;
    vector<node> closed;

    open.push_back({start,0,h(start,end),-1});

    while(!open.empty()){

        int best_index = lowest_f(open);
        node current = open[best_index];

        open.erase(open.begin()+best_index);
        closed.push_back(current);

        if(same(current.pos,end))
            return reconstruct(closed,current);

        vector<cords> surr = surroundings(current.pos);

        for(auto &n : surr){

            if(inClosed(closed,n))
                continue;

            double tentative_g = current.g + euclidean(current.pos,n);

            bool inOpen=false;

            for(auto &o : open){
                if(same(o.pos,n)){
                    inOpen=true;
                    if(tentative_g < o.g){
                        o.g = tentative_g;
                        o.f = o.g + h(n,end);
                        o.parent = closed.size()-1;
                    }
                }
            }

            if(!inOpen){
                open.push_back({n,
                                tentative_g,
                                tentative_g + h(n,end),
                                (int)closed.size()-1});
            }
        }
    }

    return {};
}

void printMap(vector<cords> path, cords start, cords end){

    for(int y=0;y<ysize;y++){
        for(int x=0;x<xsize;x++){

            cords p = {x,y};

            if(same(p,start)) cout<<"S ";
            else if(same(p,end)) cout<<"E ";
            else if(mapa[x][y]==1) cout<<"# ";
            else{
                bool onPath=false;
                for(auto &c : path)
                    if(same(c,p)) onPath=true;

                if(onPath) cout<<"* ";
                else cout<<". ";
            }
        }
        cout<<endl;
    }
}

int main(){

    cout<<"Map width: ";
    cin>>xsize;
    cout<<"Map height: ";
    cin>>ysize;

    mapa.assign(xsize, vector<int>(ysize,0));

    int walls;
    cout<<"How many obstacles do you wish to add? ";
    cin>>walls;

    cout<<"Wall coordinates (x y):\n";
    for(int i=0;i<walls;i++){
        int x,y;
        cin>>x>>y;
        if(x>=0 && y>=0 && x<xsize && y<ysize)
            mapa[x][y]=1;
    }

    cords start, end;

    cout<<"Start x y: ";
    cin>>start.x>>start.y;

    cout<<"End x y: ";
    cin>>end.x>>end.y;

    vector<cords> path = astar(start,end);

    if(path.empty()){
        cout<<"\nno path found!\n";
        return 0;
    }

    cout<<"\nMapa:\n\n";
    printMap(path,start,end);

    double dist=0;
    for(int i=1;i<path.size();i++)
        dist += euclidean(path[i-1],path[i]);

    cout<<"\nPath length = "<<dist<<endl;

    return 0;
}
