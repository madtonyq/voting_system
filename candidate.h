#pragma once 
#include <bits/stdc++.h> 

class candidate { 
    private:
    std::string candidate_id_;
    std::string candidate_name_ ;
    std::string candidate_party_; 
    std::string candidate_email_;
    std::string candidate_phone_;
    std::string candidate_gender_;
    int candidate_age_;
    int candidate_votecount_; 
    public: 
    candidate (const std::string& id, const std::string& name, const std::string& party);
    std::string get_cand_id() const ; 
    std::string get_cand_name() const ; 
    std::string get_cand_party() const; 
    std::string get_cand_email() const;
    std::string get_cand_phone() const; 
    std::string get_cand_gender() const; 
    int get_cand_age() const; 
    int get_cand_votecount() const; 

    void set_candemail(const std::string& email); 
    void set_candphone(const std::string& phone); 
    void set_candgender(const std::string& gender); 
    void set_candage(const int& age); 
    void set_candvotecoutnt(const int& votecount); 
    void incrementVoteCount();
}; 