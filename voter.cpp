#include "voter.h"

voter::voter(const std::string& id, const std::string& name, const std::string& password): 
voter_id_{id}, voter_name_{name}, voter_password_{password} 
{}

std::string voter::get_voterid() const{
    return voter_id_; 
}

std::string voter::get_votername() const{
    return voter_name_; 
}

std::string voter::get_voterpassw() const{
    return voter_password_;
} 
std::string voter::get_voteremail() const{
    return voter_email_;
}
std::string voter::get_votergender() const{
    return voter_gender_; 
} 
std::string voter::get_voterphone() const{
    return voter_phone_; 
}
int voter::get_voterage() const {
    return voter_age_; 
}

void voter::set_voteremail(const std::string& email) {
    this->voter_email_; 
}
void voter::set_votergender(const std::string& gender) {
    this->voter_gender_; 
}
void voter::set_voterage(const int& age)  { 
    this->voter_age_; 
}
void voter::set_voterphone(const std::string& phone) { 
    this->voter_phone_; 
}