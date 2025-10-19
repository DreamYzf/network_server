#include "server.hpp"
#include <iostream>

int main(){
    try{
        Server server(9999);
        
        if(!server.start()){
            std::cerr << "Failed to start server" << std::endl;
            return -1;
        }
    }catch(const std::exception& e){
        std::cerr << "Exception: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}
