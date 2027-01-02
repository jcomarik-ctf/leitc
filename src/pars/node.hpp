#pragma once 

#include <memory>
#include <vector>
#include <string>

enum class nodeType {
    // Base AST node types:

        // Root
    
    Sequence,

        // Functions

    FuncDeclare,
    FuncCall,

        // Language constructs

    Body,
    Return,
    Import,
    Use,

        // Literals

    IntLiteral,
    StrLiteral,
    /* more */

};

struct Node {

    nodeType type;

    explicit Node(nodeType t)
        : type(t) {}

    virtual ~Node() = default;

};

using NodePtr = std::unique_ptr<Node>;

struct IntLiteral : Node {

    long long value;

    explicit IntLiteral(long long v) 
        : Node(nodeType::IntLiteral) , value(v) {}
};

struct StrLiteral : Node {

    std::string value;

    explicit StrLiteral(std::string v)
        : Node(nodeType::StrLiteral) , value(std::move(v)) {}
};

struct Return : Node {

    NodePtr value;

    explicit Return(NodePtr v)
        : Node(nodeType::Return) , value(std::move(v)) {}

};

struct Import : Node {

    std::vector<NodePtr> packets;

    Import() : Node(nodeType::Import) {}

};

struct Sequence : Node {

    std::vector<NodePtr> statements;

    Sequence() : Node(nodeType::Sequence) {}
};

// function declare structures 
struct Parameter {

    std::string dataType;
    std::string name;

};

struct Body : Node {

    std::vector<NodePtr> statements;

    Body() : Node(nodeType::Body) {}
};

struct FuncDeclare : Node {

    std::string FuncName;
    std::string ReturnType;

    std::vector<Parameter> parameters;
    std::unique_ptr<Body> body;

    FuncDeclare(std::string fn , std::string rt , std::vector<Parameter> prs , std::unique_ptr<Body> b)
        :   Node(nodeType::Body), FuncName(std::move(fn)), ReturnType(std::move(rt)), parameters(std::move(prs)),
            body(std::move(b)) {}

};

// function call

struct FuncCall : Node {

    std::string FuncName;
    std::vector<NodePtr> args;

    FuncCall(std::string fn , std::vector<NodePtr> args)
        :   Node(nodeType::FuncCall) , FuncName(std::move(fn)) , args(std::move(args)) {}
};
