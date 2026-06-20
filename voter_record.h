#pragma once
#include <bits/stdc++.h> 
#include "voter.h" 
#include "candidate.h"

class voterrecord{
    private: 
    std::string voterid_; 
    std::string candid_; 
    time_t timestamp_ ; 
    public: 
    voterrecord (const std::string& voterid, const std::string& candid, time_t timestamp );
    std::string toString() const ;
    std::string get_voterid() const; 
    std::string get_candid() const;
    time_t get_timestamp() const;  
     
}; 