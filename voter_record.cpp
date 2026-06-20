#include "voter_record.h" 


voterrecord::voterrecord(const std::string& voterid, const std::string& candid, time_t timestamp ) : 
voterid_{voterid}, candid_{candid}, timestamp_{timestamp} 
{}

std::string voterrecord::get_candid() const {
    return candid_; 
}

std::string voterrecord::get_voterid() const{
    return voterid_;  
}

time_t voterrecord::get_timestamp() const{ 
    return timestamp_; 
}
std::string voterrecord::toString() const {
    std::ostringstream oss ;
    char buffer[80]; 
    struct tm* timeinfo = localtime(&timestamp_);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    oss << "VoteRecord[Voter: " << voterid_ 
        << " -> Candidate: " << candid_ 
        << " at " << buffer << "]";
    return oss.str();
}