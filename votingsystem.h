#pragma once 
#include <bits/stdc++.h> 
#include "voter_record.h"
#include "voter.h"
#include "candidate.h" 

class votingsystem {
    private: 
    static votingsystem* instance;
    static std::mutex instanceMutex_;
    
    std::map<std::string, voter> voters_;
    std::map<std::string, candidate> candidates_;
    std::map<std::string, std::atomic<int>> voteCount_;
    std::set<std::string> votedVoters_;
    mutable std::shared_mutex votingLock_;
    std::atomic<bool> isVotingOpen_;
    std::queue<voterrecord> voteAuditLog_;
    mutable std::mutex logMutex_;
    
    votingsystem();
    votingsystem(const votingsystem&) = delete;
    votingsystem& operator=(const votingsystem&) = delete; 
    public: 
    static votingsystem* getinstance() ; 
    static void destroyInstance();
    
    // Write operations (exclusive lock)
    void registerVoter(const std::string& voterId, 
                      const std::string& name, 
                      const std::string& password);
    void registerCandidate(const std::string& candidateId, 
                          const std::string& name, 
                          const std::string& party);
    void startVoting();
    void endVoting();
    bool castVote(const std::string& voterId, const std::string& candidateId);
    
    // Read operations (shared lock)
    bool isVotingOpen() const;
    std::map<std::string, int> getCurrentResults() const;
    std::vector<voterrecord> getAuditLog() const;
    bool hasVoterVoted(const std::string& voterId) const;
    bool voterExists(const std::string& voterId) const;
    bool candidateExists(const std::string& candidateId) const;
    voter getVoter(const std::string& voterId) const;
    candidate getCandidate(const std::string& candidateId) const;
    std::vector<voter> getAllVoters() const;
    std::vector<candidate> getAllCandidates() const;
    
};