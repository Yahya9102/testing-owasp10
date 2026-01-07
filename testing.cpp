
/*

BROKEN ACCESS CONTROLL


// getAccount endpoint
std::string getAcount(int requestedAccountId, int authenticatedUserId) {

// Problemet här är att vi inte kollar om authenticatedUserId äger requestedAccountId

    return db.query("SELECT * FROM accounts WHERE id = " + std::to_string(requestedAccountId))
}

--------------

CORRECT WAY


// getAccount endpoint
std::string getAcount(int requestedAccountId, int authenticatedUserId, bool isAdmin) {
    if(isAdmin){
            return db.query("SELECT * FROM accounts WHERE id = ?", requestedAccountId)
    }

    int ownerId = db.queryIntPrepared("SELECT owern_user_id FROM  accounts where id = ?", requestedAccountId)
    

    if(ownerId != authenticatedUserId){
        throw std::runtime_error("403 forbidden")
    }
    
    return db.queryPrepared("SELECT * FROM accounts where id = ?", requestedAccountId)

}


*/


/*
    Cryptographic failure

    WRONG WAY
    const std::string JWT_SECRET = "SUPERSECRET123"

    
    ----

    CORRECT WAY

    std::string getJwtSecret() {
        const char* v = std::getenv("JWT_SECRET")
        
        if(!v) throw std::runtime_error("JWT_SECRET NOT SET")
        
        return std::string(v)
    }

*/

/*
SQL INJECTIONS

    THE BAD WAY

    
    std::string login(const std::string& user, const std::string& pass) {
    

        // KONKATENERAR INPUT I SQL ALDRIG GÖRA DET!!
        std::string sql = "SELECT id FROM users WHERE username" + user + "AND password = " + pass + "";

        return db.query(sql)
    }


    -----------
    CORRECT WAY 
 
std::string login(const std::string& user, const std::string& pass) {
    
    // VALIDATE USERNAME
    
    return db.queryPrepared("SELECT id from users WHERE username=? AND password=2", user, pass)

}

*/



/*
    IDENTIFICATION AND AUTHENTICATION FAILURES


    BEGRÄNSA ANTAL INLOGG FÖRSÖK

    
    struct loginState {
    int failedAttempts = 0;
    std::time_t lockedUntil = 0;
    }

    bool canAttemt(loginState& st) {
        return std::time(nullptr) >= st.lockedUntil
    }

    void recordFailure(loginState& st) {
        st.failedAttempts++;
        if(st.failedAttempts >= 5) {
            st.lockedUntil = std::time(nullptr) ++ 30 * 60;
            st.failedAttempts = 0;
        }
    }


*/




/*

Security logging and monitoring failures


void logSecurityEvents(const std::string& event, const std::string& user, const std::string& ip) {
    stod::cout << "[SECURITY]  EVENTS " << events 
                << "user=" user
                << "ip=" << ip
                << "ts= " << std::time(nullptr)
}


*/



/*

SSRF Server side Request Forgery

bool isAllowedHost(const std::string& host) {
    return host == "ical.example.com" || host == "aws.com
}


*/








