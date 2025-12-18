#include <iostream>
#include <vector>   
#include <algorithm>
using namespace std;

/*
    欧几里得距离-未开方；
*/
int compute_distance(vector<int> &a,  vector<int>& b){
    int ans = 0;
    for(int i = 0; i < a.size(); i++){
        ans += abs(a[i] - b[i]) * abs(a[i] - b[i]);
    }
    return ans;
}

/*
    输入：客户数量，每个客户端的特征数量，聚类个数；
    输出：聚类中心，新客户的类别；
*/
int main(){
    int clients_num, features_per_client, K;
    cin>> clients_num >> features_per_client >> K;

    // 输入客户
    vector<vector<int>> clients(clients_num);
    for(int i = 0; i < clients_num; i++){
        clients[i].resize(features_per_client);
        for(int j = 0; j < features_per_client; j++){
            cin >> clients[i][j];
        }
    }

    // 输入新客户
    vector<int> new_client(features_per_client);
    for(int i=0; i<features_per_client; i++){
        cin >> new_client[i];
    }

    // 初始化中心，题目要求前K个；
    vector<vector<int>> centers(K);
    for(int i=0; i<K; i++){
        centers[i] = clients[i];
    }

    int fen = clients_num / K;
    int over = clients_num % K;

    vector<int> cap(K);
    for(int i=0; i<K; i++){
        cap[i] = (i<over) ? fen + 1 : fen;
    }

    while(1){
        vector<vector<vector<int>> > groups(K);
        vector<int> group_size(K, 0);

        for(auto& client:clients){
            vector<pair<int, int>> distances;
            for(int i=0; i<K; i++){
                int dist = compute_distance(client, centers[i]);
                distances.emplace_back(dist, i);
            }

            sort(distances.begin(), distances.end(),
            [](const pair<int, int>& a, const pair<int, int> &b){
                if(a.first != b.first) return a.first < b.first;
                return a.second < b.second;
            });

            bool assign = false;
            for(auto& [dist, cid]: distances){
                if(group_size[cid] < cap[cid]){
                    groups[cid].push_back(client);
                    group_size[cid]++;
                    assign =true;
                    break;
                }
            }

            if(!assign){
                groups[0].push_back(client);
                group_size[0]++;
            }
        }


        vector<vector<int>> new_centers(K, vector<int>(features_per_client, 0));
        for(int i=0; i<K; i++){
            if(groups[i].empty()){
                new_centers[i] = centers[i];
            }else{
                for(int j=0; j<features_per_client; j++){
                    int sum = 0;
                    for(auto& cus: groups[i]){
                        sum+=cus[j];
                    }
                    new_centers[i][j] = int(sum / groups[i].size());
                }
            }
        }

        // 如果聚类中心没变化了，就停止聚类；
        if(new_centers != centers){
            centers = new_centers;
        }else{
            break;
        }
    } 

    // 输出聚类中心
    sort(centers.begin(), centers.end());
    for(int i=0; i<K; i++){
        for(int j=0; j<features_per_client; j++){
            cout<< centers[i][j];
            if(j < features_per_client-1) // 最后不加空格
                cout<<" ";
        }
        cout<<"\n";
    }

    // 新客户分类，简单算一下；
    int min_dist = INT32_MAX;
    int choose = 0;
    for(int i=0; i<K; i++){
        int tmp_dis = compute_distance(new_client, centers[i]);
        if(tmp_dis < min_dist){
            min_dist = tmp_dis;
            choose = i;
        }
    }

    // 题目要求序号从1开始；
    cout<< choose+1 <<endl;
    return 0;
}