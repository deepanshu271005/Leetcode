class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int>freq(26,0);
        for(auto i:s){
            freq[i-'a']++;
        }
        int ans=0;
        priority_queue<int,vector<int>,greater<int>>pq;
        for(auto i:freq){
            if(i)
            pq.push(i);
        }
        if(pq.size()<k)return ans;
        while(pq.size()!=k){
            ans+= pq.top();
            pq.pop();
        }
        
        return ans;
    }
};