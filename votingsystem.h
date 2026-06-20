#pragma once 
#include <bits/stdc++.h> 
#include "voter_record.h"
#include "voter.h"
#include "candidate.h" 

class votingsystem {
    private: 
    static votingsystem* instance;
    static std::mutex instancemutex; 
    std::map<std::string, voter> voters;
    std::map<std::string, candidate> candidates; 
    std::map<std::string, std::atomic<int>> votecount; 
    std::set<std::string> votedvoters;
    mutable std::shared_mutex votingLock;    // Read-Write Lock
    std::atomic<bool> isvotingopen; 
    std::queue<voterrecord> voteauditlog; 
    std::mutex logMutex;
    public: 
    static votingsystem* getinstance();  

    bool isvotingopen ; 
};