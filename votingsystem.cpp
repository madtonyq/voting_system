#include "votingsystem.h"

votingsystem* votingsystem::instance = nullptr; 
std::mutex votingsystem::instanceMutex_; 

votingsystem::votingsystem() : isVotingOpen_(false) {}

votingsystem* votingsystem::getinstance() {
    std::lock_guard<std::mutex> lock(instanceMutex_); 
    if(instance == nullptr){
        instance = new votingsystem(); 
    }
    return instance ; 
}
void votingsystem::destroyInstance(){
    std::lock_guard<std::mutex> lock(instanceMutex_);
    delete instance; 
    instance = nullptr; 
}
// Write operations (exclusive lock)
void votingsystem::registerVoter(const std::string& voterId, 
                      const std::string& name, 
                      const std::string& password){
    std::unique_lock<std::shared_mutex> lock(votingLock_); 
    if(voters_.find(voterId) != voters_.end()){
        throw std::runtime_error("Voter is already registered"); 
    }
    voter voter(voterId, name, password); 
    voters_[voterId] = voter; 
}
void votingsystem::registerCandidate(const std::string& candidateId, 
                          const std::string& name, 
                          const std::string& party){
    std::unique_lock<std::shared_mutex> lock(votingLock_);
    if(candidates_.find(candidateId) != candidates_.end()){
        throw std::runtime_error("Candidate is already registered"); 
    }
    candidate candidate(candidateId, name, party); 
    candidates_[candidateId] = candidate; 
    voteCount_[candidateId] = 0 ; 
}
void votingsystem::startVoting(){
    std::unique_lock<std::shared_mutex> lock(votingLock_); 
    isVotingOpen_ = true; 
}
void votingsystem::endVoting(){
    std::unique_lock<std::shared_mutex> lock(votingLock_);
    isVotingOpen_ = false; 
}
bool votingsystem::castVote(const std::string& voterId, const std::string& candidateId){
    std::unique_lock<std::shared_mutex> lock(votingLock_); 

    if(!isVotingOpen_) return false;
    if(voters_.find(voterId) == voters_.end()) return false; 
    if(votedVoters_.find(voterId) != votedVoters_.end()) return false; 
    if(candidates_.find(candidateId) == candidates_.end()) return false ;
    
    time_t now = time(nullptr); 
    voterrecord record(voterId, candidateId, now); 
    {
        std::lock_guard<std::mutex> logLock(logMutex_); 
        voteAuditLog_.push(record); 
    }
    voteCount_[candidateId] ++;
    votedVoters_.insert(voterId); 

    candidates_[candidateId].incrementVoteCount();

    return true; 
}
    
    // Read operations (shared lock)
bool votingsystem::isVotingOpen() const{
    std::shared_lock<std::shared_mutex> lock(votingLock_); 
    return isVotingOpen_;
}
std::map<std::string, int> votingsystem::getCurrentResults() const{
    std::shared_lock<std::shared_mutex> lock(votingLock_); 
    std::map<std::string, int> results; 
    for(const auto& pair: voteCount_){
        results[pair.first] = pair.second.load(); 
    }
    return results; 
}
std::vector<voterrecord> votingsystem::getAuditLog() const{
    std::shared_lock<std::shared_mutex> lock(votingLock_); 
    std::lock_guard<std::mutex> logLock(logMutex_); 

    std::vector<voterrecord> result;
    std::queue<voterrecord> temp = voteAuditLog_; 
    while(!temp.empty()){
        result.push_back(temp.front()); 
        temp.pop(); 
    }
    return result; 
}
bool votingsystem::hasVoterVoted(const std::string& voterId) const{
    std::shared_lock<std::shared_mutex> lock(votingLock_); 
    return votedVoters_.find(voterId) != votedVoters_.end(); 
}
bool votingsystem::voterExists(const std::string& voterId) const{
    std::shared_lock<std::shared_mutex> lock(votingLock_);
    return voters_.find(voterId) != voters_.end(); 
}
bool votingsystem::candidateExists(const std::string& candidateId) const{
    std::shared_lock<std::shared_mutex> lock(votingLock_);
    return candidates_.find(candidateId) != candidates_.end(); 
}
voter votingsystem::getVoter(const std::string& voterId) const{
    std::shared_lock<std::shared_mutex> lock(votingLock_); 
    auto it = voters_.find(voterId); 
    if(it == voters_.end()){
        throw std::runtime_error("voter not found"); 
    }
    return it->second; 
}
candidate votingsystem::getCandidate(const std::string& candidateId) const{
    std::shared_lock<std::shared_mutex> lock(votingLock_); 
    auto it = candidates_.find(candidateId); 
    if(it == candidates_.end()){
        throw std::runtime_error("candidate not found");
    }
    return it->second; 
}
std::vector<voter> votingsystem::getAllVoters() const{
    std::shared_lock<std::shared_mutex> lock(votingLock_);
    std::vector<voter> results; 
    for(const auto& pair: voters_){
        results.push_back(pair.second); 
    }
    return results; 
}
std::vector<candidate> votingsystem::getAllCandidates() const{
    std::shared_lock<std::shared_mutex> lock(votingLock_); 
    std::vector<candidate> results;
    for(const auto& pair: candidates_){
        results.push_back(pair.second);
    }
    return results;
}

    

