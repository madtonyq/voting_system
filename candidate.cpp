#include "candidate.h"

candidate::candidate(const std::string& id, const std::string& name, const std::string& party):
candidate_id_{id}, candidate_name_{name}, candidate_party_{party}
{}

std::string candidate::get_cand_id() const{
    return candidate_id_; 
}
std::string candidate::get_cand_name() const {
    return candidate_name_; 
}
std::string candidate::get_cand_party() const{
    return candidate_party_; 
}
std::string candidate::get_cand_email() const{
    return candidate_email_; 
}
std::string candidate::get_cand_phone() const{
    return candidate_phone_;
}
std::string candidate::get_cand_gender() const{
    return candidate_gender_; 
}
int candidate::get_cand_age() const{
    return candidate_age_; 
}
int candidate::get_cand_votecount() const{
    return candidate_votecount_; 
}

void candidate::set_candemail(const std::string& email){
    this->candidate_email_; 
}
void candidate::set_candphone(const std::string& phone){
    this->candidate_phone_; 
}
void candidate::set_candgender(const std::string& gender){
    this->candidate_gender_; 
}
void candidate::set_candage(const int& age){
    this->candidate_age_; 
}
void candidate::set_candvotecoutnt(const int& votecount){
    this->candidate_votecount_; 
}
void candidate::incrementVoteCount() { 
    this->candidate_votecount_++; }