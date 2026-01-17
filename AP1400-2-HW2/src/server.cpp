#include "server.h"
#include "client.h"
#include "crypto.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>

Server::Server(){}
std::vector<std::string> pending_trxs;

std::shared_ptr<Client> Server::add_client(std::string id){
    if(this->get_client(id) == nullptr){
        std::shared_ptr<Client> client_ptr = std::make_shared<Client>(id,*this);
        this->clients[client_ptr] = 5.0;
        return client_ptr;
    }
    else{
        std::string new_id;
        int a1 = rand() % 10;
        int a2 = rand() % 10;
        int a3 = rand() % 10;
        int a4 = rand() % 10;
        new_id = id + std::to_string(a1) + std::to_string(a2) + std::to_string(a3) + std::to_string(a4);
        std::shared_ptr<Client> client_ptr = std::make_shared<Client>(new_id,*this);
        clients[client_ptr] = 5.0;
        return client_ptr;
    }
}

std::shared_ptr<Client> Server::get_client(std::string id) const{
    for(auto i = clients.begin();i != clients.end();++i){
        if(i->first->get_id().compare(id) == 0){
            return i->first;
        }
    }
    return nullptr;
}

double Server::get_wallet(std::string id) const{
    double currency = 0.0;
    bool exist_flag = false;
    for(auto i = clients.begin();i != clients.end();++i){
        if(id.compare(i->first->get_id()) == 0){
            currency = clients.at(i->first);
            exist_flag = true;
        }
    }
    if(exist_flag){
        return currency;
    }
    else{
        throw std::logic_error("Client does not exist!");
    }
}

bool Server::parse_trx(std::string trx, std::string& sender, std::string& receiver, double& value) const{
    std::vector<std::string> result;
    std::string temp;
    std::istringstream input_stream(trx);
    while(std::getline(input_stream,temp,'-')){
        result.push_back(temp);
    }
    if(result.size() == 3){
        try{
            sender = result.at(0);
            receiver = result.at(1);
            value = std::stod(result.at(2));
            return true;
        }
        catch(std::exception){
            throw std::runtime_error("Invalid input!");
            return false;
        }
    }
    else{
        throw std::runtime_error("Invalid input!");
        return false;
    }
}

bool Server::add_pending_trx(std::string trx, std::string signature) const{
    std::string sender_id;
    std::string receiver_id;
    double value;
    this->parse_trx(trx,sender_id,receiver_id,value);
    std::shared_ptr<Client> sender_ptr = this->get_client(sender_id);
    std::string sign_message = sender_ptr->sign(signature);
    bool authentic = crypto::verifySignature(sender_ptr->get_publickey(), trx, signature);
    if(authentic){
        pending_trxs.push_back(trx);
    }
    return authentic;
}

size_t Server::mine() {
    std::string mempool{};
    for(const auto& trx : pending_trxs){
        mempool += trx;
    }
    size_t winner_nonce = 0;
    std::shared_ptr<Client> winner = nullptr;
    std::string winner_hash;
    while (!winner) {
        for (const auto& pair : clients) {
            size_t nonce = pair.first->generate_nonce();
            std::string hash = crypto::sha256(mempool + std::to_string(nonce));
            if (hash.substr(0, 10).find("000") != std::string::npos) {
                winner = pair.first;
                winner_nonce = nonce;
                winner_hash = hash;
                break;
            }
        }
    }
    std::cout << "WINER is: " << winner->get_id() << std::endl;
    clients[winner] += 6.25;
    for (const auto& trx : pending_trxs) {
        std::string sender, receiver;
        double value;
        parse_trx(trx, sender, receiver, value);
        std::shared_ptr<Client> sender_ptr = this->get_client(sender);
        std::shared_ptr<Client> receiver_ptr = this->get_client(receiver);
        if (sender_ptr && receiver_ptr) {
            clients[sender_ptr] -= value;
            clients[receiver_ptr] += value;
        }
    }
    pending_trxs.clear();
    return winner_nonce;
}

void show_wallets(const Server& server)
{
    std::cout << std::string(20, '*') << std::endl;
    for(const auto& client: server.clients)
        std::cout << client.first->get_id() <<  " : "  << client.second << std::endl;
    std::cout << std::string(20, '*') << std::endl;
}
