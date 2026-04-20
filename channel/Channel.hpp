#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <iostream>
#include <vector>
class Client;


class Channel
{
private:
    std::string _name;
    std::string _topic;
    std::string _password;
    std::vector<Client *> _client;
    std::vector<Client *> _admin;
    std::size_t _limit;
    int _count;
    bool _inviteOnly;
    bool _setTopic;
    bool _setLimit;
    std::size_t _Limite;
    std::vector<std::string> _invitedUsers;

public:
    Channel(std::string name);
    void set_password(std::string password);
    void set_topic(std::string topic);
    void add_mumber(Client &client);
    void set_admin(Client &client);
    std::string get_topic();
    std::string get_name();
    std::vector<Client *> &get_admin();
    void removeMember(size_t j, size_t k, Client *client);
    void rm_rfOp(size_t index);
    size_t get_count();
    std::vector<Client *> &get_client();
    std::string get_password();
    void broadcast(Client &sender, const std::string& message);
    void setInviteFlag(bool flag);
    bool getInviteFlag();
    void setInvitedUsers(std::string user);
    std::vector<std::string> invitedUsers();
    void setTopicFlag(bool flag);
    bool getTopicFlag();
    void setLimit(std::size_t num);
    void setLimitFlag(bool flag);
    std::size_t getLimit();
    bool getLimitFlag();
    void removeFromInvite(size_t value);
};

#endif