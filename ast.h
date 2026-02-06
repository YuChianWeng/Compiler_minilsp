#ifndef AST_H
#define AST_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

using namespace std;

class Node;
class Env;

// 使用原始指標
using NodeVector = vector<Node*>;
using IdVector = vector<string>;

enum NodeType { NODE_NUM, NODE_BOOL, NODE_ID, NODE_FUN, NODE_CALL, NODE_DEF, NODE_BLOCK };

class Env {
public:
    map<string, Node*> table;
    Env* outer; 

    Env(Env* _outer = nullptr) : outer(_outer) {}

    void define(string name, Node* val) {
        table[name] = val;
    }

    Node* lookup(string name);
};

class Node {
public:
    NodeType type;
    virtual ~Node() {} 
    
    virtual Node* eval(Env* env) { return nullptr; }

    virtual int getNum() const { return 0; }
    virtual bool getBool() const { return false; }
};

class NumNode : public Node {
public:
    int val;
    NumNode(int v) : val(v) { type = NODE_NUM; }
    int getNum() const override { return val; }
    Node* eval(Env* env) override { return new NumNode(val); }
};

class BoolNode : public Node {
public:
    bool val;
    BoolNode(bool v) : val(v) { type = NODE_BOOL; }
    bool getBool() const override { return val; }
    Node* eval(Env* env) override { return new BoolNode(val); }
};

class IdNode : public Node {
public:
    string name;
    IdNode(string n) : name(n) { type = NODE_ID; }
    Node* eval(Env* env) override { return env->lookup(name); }
};

class DefNode : public Node {
public:
    string name;
    Node* valExp;
    DefNode(string n, Node* v) : name(n), valExp(v) { type = NODE_DEF; }
    
    Node* eval(Env* env) override {
        Node* val = valExp->eval(env);
        env->define(name, val);
        return val;
    }
};

class BlockNode : public Node {
public:
    vector<Node*> defs;
    Node* body;
    
    BlockNode(vector<Node*> d, Node* b) : defs(d), body(b) { type = NODE_BLOCK; }
    
    Node* eval(Env* env) override {
        for(auto d : defs) d->eval(env);
        return body->eval(env);
    }
};

class FunNode : public Node {
public:
    IdVector params;
    Node* body;
    Env* closureEnv; 

    FunNode(IdVector p, Node* b, Env* env) 
        : params(p), body(b), closureEnv(env) { type = NODE_FUN; }

    Node* eval(Env* env) override {
        return new FunNode(params, body, env);
    }
};

class CallNode : public Node {
public:
    string op; 
    Node* callable;
    NodeVector args;

    CallNode(string _op, NodeVector _args) : op(_op), args(_args), callable(nullptr) { type = NODE_CALL; }

    CallNode(Node* _callable, NodeVector _args) : op(""), args(_args), callable(_callable) { type = NODE_CALL; }

    Node* eval(Env* env) override;
};

inline Node* Env::lookup(string name) {
    if (table.count(name)) return table[name];
    if (outer) return outer->lookup(name);
    cout << "Error: Unbound variable " << name << endl;
    exit(1);
}

inline Node* CallNode::eval(Env* env) {
    Node* funcNode = nullptr;

    if (callable) {
        funcNode = callable->eval(env);
    } else {
        if (op == "+" || op == "-" || op == "*" || op == "/" || op == "mod" || 
            op == ">" || op == "<" || op == "=") {
            
            vector<int> nums;
            for(auto arg : args) {
                Node* res = arg->eval(env);
                if(res->type != NODE_NUM) { cout << "Type error!" << endl; exit(1); }
                nums.push_back(res->getNum());
            }
            
            if (op == "+") {
                int sum = 0;
                for(int n : nums) sum += n;
                return new NumNode(sum);
            }
            if (op == "*") {
                int prod = 1;
                for(int n : nums) prod *= n;
                return new NumNode(prod);
            }
            if (op == "-") return new NumNode(nums[0] - nums[1]);
            if (op == "/") {
                if(nums[1] == 0) { cout << "Error: Divide by zero" << endl; exit(1); }
                return new NumNode(nums[0] / nums[1]);
            }
            if (op == "mod") return new NumNode(nums[0] % nums[1]);
            if (op == ">") return new BoolNode(nums[0] > nums[1]);
            if (op == "<") return new BoolNode(nums[0] < nums[1]);
            if (op == "=") {
                 for(size_t i=1; i<nums.size(); i++) if(nums[i] != nums[0]) return new BoolNode(false);
                 return new BoolNode(true);
            }
        }

        if (op == "and") {
            for(auto arg : args) if (!arg->eval(env)->getBool()) return new BoolNode(false);
            return new BoolNode(true);
        }
        if (op == "or") {
            for(auto arg : args) if (arg->eval(env)->getBool()) return new BoolNode(true);
            return new BoolNode(false);
        }
        if (op == "not") {
            return new BoolNode(!args[0]->eval(env)->getBool());
        }

        if (op == "if") {
            if (args[0]->eval(env)->getBool()) return args[1]->eval(env);
            else return args[2]->eval(env);
        }

        try { funcNode = env->lookup(op); } 
        catch (...) { cout << "Error: Unbound variable " << op << endl; exit(1); }
    }

    if (funcNode && funcNode->type == NODE_FUN) {
        FunNode* fn = (FunNode*)funcNode;
        Env* newEnv = new Env(fn->closureEnv); // 永遠不 delete 這個 Env
        
        for(size_t i=0; i<fn->params.size(); i++) {
            if(i < args.size()) {
                newEnv->define(fn->params[i], args[i]->eval(env));
            }
        }
        return fn->body->eval(newEnv);
    }

    cout << "Error: Not a function: " << op << endl; exit(1);
    return nullptr;
}

#endif