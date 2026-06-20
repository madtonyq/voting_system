#pragma once 
#include <bits/stdc++.h> 

class voter{
    private:
    std::string voter_id_;
    std::string voter_name_;
    std::string voter_password_;
    std::string voter_email_; 
    std::string voter_gender_;
    std::string voter_phone_; 
    int voter_age_; 
    public: 
    voter(const std::string& id, const std::string& name, const std::string& password);
    std::string get_voterid() const ; 
    std::string get_votername() const; 
    std::string get_voterpassw() const; 
    std::string get_voteremail() const; 
    std::string get_votergender() const;
    std::string get_voterphone() const;  
    int get_voterage() const; 

    void set_voteremail(const std::string& email) ; 
    void set_votergender(const std::string& gender) ; 
    void set_voterage(const int& age) ; 
    void set_voterphone(const std::string& phone); 
}; 