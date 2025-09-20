#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <jsonrpccpp/server/abstractserver.h>
#include <jsonrpccpp/server/connectors/httpserver.h>
#include <json/json.h>
#include <string>
#include <chrono>

using namespace jsonrpc;

class A2AServer : public AbstractServer<A2AServer> {
public:
    A2AServer(AbstractServerConnector &conn) : AbstractServer<A2AServer>(conn) {
        // Keep the ping method for testing
        this->bindAndAddMethod(jsonrpc::Procedure("ping", jsonrpc::PARAMS_BY_NAME, jsonrpc::JSON_STRING, nullptr),
                               &A2AServer::Ping);
        
        // A2A Protocol message/send method
        // Per spec: https://a2a-protocol.org/latest/specification/#711-messagesendparams-object
        this->bindAndAddMethod(jsonrpc::Procedure(
            "message/send", 
            jsonrpc::PARAMS_BY_NAME, 
            jsonrpc::JSON_OBJECT, 
            "recipient", jsonrpc::JSON_OBJECT, 
            "content", jsonrpc::JSON_OBJECT,
            "thid", jsonrpc::JSON_STRING, false,
            "pthid", jsonrpc::JSON_STRING, false,
            "from", jsonrpc::JSON_OBJECT, false,
            "to", jsonrpc::JSON_ARRAY, false,
            "created_time", jsonrpc::JSON_INTEGER, false,
            "expires_time", jsonrpc::JSON_INTEGER, false,
            "body", jsonrpc::JSON_OBJECT, false,
            "attachments", jsonrpc::JSON_ARRAY, false,
            nullptr),
            &A2AServer::MessageSend);
    }
    
    void Ping(const Json::Value &request, Json::Value &response) {
        response = "pong";
    }
    
    void MessageSend(const Json::Value &request, Json::Value &response) {
        // Implementation of the message/send method
        // Extract required parameters
        Json::Value recipient = request["recipient"];
        Json::Value content = request["content"];
        
        // Handle optional parameters
        std::string thid = request.isMember("thid") ? request["thid"].asString() : "";
        std::string pthid = request.isMember("pthid") ? request["pthid"].asString() : "";
        
        // Generate message ID (simple timestamp-based implementation)
        std::string messageId = generateMessageId();
        
        // Log the request (for debugging)
        std::cout << "Received message/send request:" << std::endl;
        std::cout << "  Recipient: " << recipient.toStyledString();
        std::cout << "  Content: " << content.toStyledString();
        if (!thid.empty()) std::cout << "  Thread ID: " << thid << std::endl;
        
        // Create the response
        response["id"] = messageId;
        response["status"] = "OK";
    }
    
private:
    // Helper method to generate a unique message ID
    std::string generateMessageId() {
        // Simple implementation - in production you would use a proper UUID
        auto now = std::chrono::system_clock::now();
        auto micros = std::chrono::duration_cast<std::chrono::microseconds>(
            now.time_since_epoch()).count();
        return "msg-" + std::to_string(micros);
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        return 1;
    }
    
    int port = std::atoi(argv[1]);
    HttpServer httpServer(port);
    A2AServer server(httpServer);
    
    std::cout << "A2A Protocol server started on port " << port << std::endl;
    std::cout << "Supported methods: ping, message/send" << std::endl;
    
    server.StartListening();
    
    // Keep the server running
    while (true) {
        sleep(1);
    }
    
    server.StopListening();
    return 0;
}

extern "C" {
void start_jsonrpc_server(int port) {
    HttpServer httpServer(port);
    A2AServer server(httpServer);

    std::cout << "A2A Protocol server started on port " << port << std::endl;
    std::cout << "Supported methods: ping, message/send" << std::endl;

    server.StartListening();

    // Keep the server running
    while (true) {
        sleep(1);
    }

    server.StopListening();
}
int fork_and_run_jsonrpc_server(int port) {
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid > 0) return pid;

    HttpServer httpServer(port);
    AbstractServerConnector& connector = httpServer;

    struct PingServer : public virtual AbstractServer<PingServer> {
        PingServer(AbstractServerConnector &conn) : AbstractServer<PingServer>(conn) {
            this->bindAndAddMethod(jsonrpc::Procedure("ping", jsonrpc::PARAMS_BY_NAME, jsonrpc::JSON_STRING, nullptr),
                                   &PingServer::Ping);
        }
        void Ping(const Json::Value &request, Json::Value &response) {
            response = "pong";
        }
    };

    PingServer server(httpServer);
    server.StartListening();

    while (true) {
        sleep(1);
    }

    server.StopListening();
    _exit(0);
}
}