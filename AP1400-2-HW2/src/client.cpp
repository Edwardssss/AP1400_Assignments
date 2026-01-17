#include "client.h"
#include "server.h"
#include "crypto.h"
#include <random>

Client::Client(std::string id, const Server& server): id(id),server(&server){
    std::string hash{crypto::sha256(id)};
    std::string public_key{}, private_key{};
    crypto::generate_key(public_key, private_key);
    this->private_key = private_key;
    this->public_key = public_key;
}

std::string Client::get_id(){
    return this->id;
}

std::string Client::get_publickey() const{
    return this->public_key;
}

double Client::get_wallet(){
    return server->get_wallet(id);
}

std::string Client::sign(std::string txt) const{
    if(txt.empty()){
        throw std::logic_error("Input can not be empty!");
    }
    return crypto::signMessage(private_key,txt);
}

bool Client::transfer_money(std::string receiver, double value){
    if(this->get_wallet() >= value){
        std::shared_ptr<Client> receiver_ptr = this->server->get_client(receiver);
        if(receiver_ptr != nullptr){
            //TODO:Transfer money
            std::string trx;
            trx = this->id + '-' + receiver + '-' + std::to_string(value);
            if(receiver_ptr->server->add_pending_trx(trx,this->sign(trx))){
                return true;
            }
            else{
                return false;
            }
        }
        else{
            //throw std::logic_error("Receiver does not exits!");
            return false;
        }
    }
    else{
        //throw std::logic_error("You don't have enough money to transfer!");
        return false;
    }
}

size_t Client::generate_nonce(){
    static std::mt19937_64 gen(std::random_device{}());
    static std::uniform_int_distribution<size_t> dist;
    size_t result = dist(gen);
    std::cout << "nonce result(" << this->id << "): " << result << std::endl;
    return result;
}

