#include "votingsystem.h"
#include <string>
#include <vector> 
#include <cassert> 

// Simple test function using assert (no iostream)
void testVotingSystem() {
    votingsystem* vs = votingsystem::getinstance();
    
    // Test registration
    vs->registerVoter("V001", "Alice", "pass123");
    vs->registerVoter("V002", "Bob", "pass456");
    vs->registerCandidate("C001", "John Doe", "Party A");
    vs->registerCandidate("C002", "Jane Smith", "Party B");
    
    // Test existence checks
    assert(vs->voterExists("V001") == true);
    assert(vs->voterExists("V999") == false);
    assert(vs->candidateExists("C001") == true);
    
    // Test voting
    vs->startVoting();
    assert(vs->isVotingOpen() == true);
    
    // Valid votes
    bool result1 = vs->castVote("V001", "C001");
    bool result2 = vs->castVote("V002", "C002");
    assert(result1 == true);
    assert(result2 == true);
    
    // Test duplicate vote
    bool result3 = vs->castVote("V001", "C002");
    assert(result3 == false);
    
    // Test non-existent voter
    bool result4 = vs->castVote("V999", "C001");
    assert(result4 == false);
    
    vs->endVoting();
    assert(vs->isVotingOpen() == false);
    
    // Test voting after closed
    bool result5 = vs->castVote("V002", "C001");
    assert(result5 == false);
    
    // Test results
    std::map<std::string, int> results = vs->getCurrentResults();
    assert(results["C001"] == 1);
    assert(results["C002"] == 1);
    
    // Test audit log
    std::vector<voterrecord> log = vs->getAuditLog();
    assert(log.size() == 2);
    assert(log[0].get_voterid() == "V001");
    assert(log[0].get_candid() == "C001");
    assert(log[1].get_voterid() == "V002");
    assert(log[1].get_candid() == "C002");
    
    // Test getVoter and getCandidate
    voter voters = vs->getVoter("V001");
    assert(voters.get_voterid() == "V001");
    assert(voters.get_votername() == "Alice");
    
    candidate candidates = vs->getCandidate("C001");
    assert(candidates.get_cand_id() == "C001");
    assert(candidates.get_cand_name() == "John Doe");
    assert(candidates.get_cand_party() == "Party A");
    assert(candidates.get_cand_votecount() == 1);
    
    // Test getAll
    std::vector<voter> allVoters = vs->getAllVoters();
    assert(allVoters.size() == 2);
    
    std::vector<candidate> allCandidates = vs->getAllCandidates();
    assert(allCandidates.size() == 2);
    
    // Clean up
    votingsystem::destroyInstance();
}

int main() {
    testVotingSystem();
    return 0;  // All assertions passed
}