#ifndef SCOPE_MANAGER_HPP
#define SCOPE_MANAGER_HPP

#include <map>
#include <string>
#include "data_type.hpp"
#include "astnode.hpp"
#include "exception.hpp"

class Var {
  public:
    std::string name;
    DataType typey;
    Var_type lety;
    long unsigned uuid;
    int scope_index;
    bool global = false;
    Var(std::string name, DataType typey, Var_type lety, long unsigned uuid, int scope_index) : name(name), typey(typey), lety(lety), uuid(uuid), scope_index(scope_index) {}
    Var() = default;
    virtual ~Var() = default;
};

class Function : public Var {
  public:
    std::vector<DataType> args_types;
    Function(std::string name, DataType typey, Var_type lety, long unsigned uuid, std::vector<DataType> args_types) : Var(name, typey, lety, uuid, 0), args_types(args_types) {}
    Function() = default; 
    std::string function_real_name;
    virtual ~Function() = default;
};

class Scope {
  public:
    Scope();
    ~Scope();
    Var* findIdentifier(std::string name){
        if(vars.find(name) == vars.end()){
          return nullptr;
        }
        return vars[name];
    } 
    void addVar(Var* v){
      if(!findIdentifier(v->name)){
          vars[v->name] = v;
      }
      else{
         Var * existing_var = findIdentifier(v->name);
         if(existing_var->lety == Var_type::FUNCTION){
            throw SemanticException(SemanticErrorType::FUNCTION_USED_AS_VARIABLE, SemanticErrorContext::Function(v->name));
         }
         throw SemanticException(SemanticErrorType::REDECLARED_IDENTIFIER, SemanticErrorContext::Identifier(v->name));
      }
    }
    void addFun(Function* function){
      if(!findIdentifier(function->name)){
        vars[function->name] = function;
      }
      else{
        throw SemanticException(SemanticErrorType::REDECLARED_FUNCTION, SemanticErrorContext::Function(function->name));
      }
    }
    void setReturnType( Function * function){
      return_function = function;
    }
    Function * getReturnType(){
      return return_function;
    }
    void setLevel(int level){
      this->level = level;
    }
    void setScopeIndex(int scope_index){
      this->scope_index = scope_index;
    }
    void setParamCount(int param_count){
      this->param_count = param_count;
    }
    int getLevel(){
      return level;
    }
    int getScopeIndex(){
      return scope_index;
    }
    int getParamCount(){
      return param_count;
    }
  private:
    std::map<std::string, Var*> vars;
    Function * return_function = nullptr;
    int level;
    int scope_index;
    int param_count;
};



class ScopeManager {
  public:
    // Default constructor
    ScopeManager() = default;
    
    // Destructor to free all allocated Var/Function objects
    ~ScopeManager() {
      for(auto* var : uuids) {
        delete var;
      }
    }
    
    // Delete copy constructor and assignment operator to prevent double deletion
    ScopeManager(const ScopeManager&) = delete;
    ScopeManager& operator=(const ScopeManager&) = delete;
    
    // Allow move constructor and move assignment
    ScopeManager(ScopeManager&& other) noexcept 
      : scopes(std::move(other.scopes)), 
        uuids(std::move(other.uuids)), 
        var_map(std::move(other.var_map)) {
      // Clear the moved-from object's uuids to prevent double deletion
      other.uuids.clear();
    }
    
    ScopeManager& operator=(ScopeManager&& other) noexcept {
      if (this != &other) {
        // Delete existing pointers in this object
        for(auto* var : uuids) {
          delete var;
        }
        // Move from other
        scopes = std::move(other.scopes);
        uuids = std::move(other.uuids);
        var_map = std::move(other.var_map);
        // Clear the moved-from object's uuids to prevent double deletion
        other.uuids.clear();
      }
      return *this;
    }
    
    void addScope(bool function_scope = false){
      scopes.push_back(Scope());
      if(scopes.size() > 1){
        scopes[scopes.size() - 1].setReturnType(scopes[scopes.size() - 2].getReturnType());
        if(function_scope){
          scopes[scopes.size() - 1].setLevel(scopes[scopes.size() - 2].getLevel() + 1);
          scopes[scopes.size() - 1].setScopeIndex(0);
          scopes[scopes.size() - 1].setParamCount(0);
        }
        else{
          scopes[scopes.size() - 1].setLevel(scopes[scopes.size() - 2].getLevel());
          // Block scopes inherit the scope_index counter from parent scope
          // so variables in nested blocks continue the numbering sequence
          scopes[scopes.size() - 1].setScopeIndex(scopes[scopes.size() - 2].getScopeIndex());
          scopes[scopes.size() - 1].setParamCount(scopes[scopes.size() - 2].getParamCount());
        }
      }
      else{
        if(function_scope){
          throw std::runtime_error("addScope(function_scope=true) on global scope");
        }
      }

    }
    void exitScope(){
      scopes.pop_back();
    }
    void addVar(const VarDecNode& node){
      Var* v = new Var(*node.name, node.type, Var_type::VAR, uuids.size(), scopes[scopes.size() - 1].getScopeIndex());
      if(scopes.size() == 1){
        v->global = true;
      }
      scopes[scopes.size() - 1].setScopeIndex(scopes[scopes.size() - 1].getScopeIndex() + 1);
      scopes[scopes.size() - 1].addVar(v);
      uuids.push_back(v);
    }
    void addVar(const LetDecNode& node){
      Var* v = new Var(*node.name, node.type, Var_type::LET, uuids.size(), scopes[scopes.size() - 1].getScopeIndex());
      if(scopes.size() == 1){
        v->global = true;
      }
      scopes[scopes.size() - 1].setScopeIndex(scopes[scopes.size() - 1].getScopeIndex() + 1);
      scopes[scopes.size() - 1].addVar(v);
      uuids.push_back(v);
    }
    void addVar(const ParamNode& node){
      Var* v = new Var(*node.name, node.type, Var_type::VAR, uuids.size(), -scopes[scopes.size() - 1].getParamCount() - 1);
      scopes[scopes.size()-1].setParamCount(scopes[scopes.size() - 1].getParamCount() + 1);
      scopes[scopes.size() - 1].addVar(v);
      uuids.push_back(v);
    }
    std::pair<Var*, int> findIdentifier(std::string * name){
      int i = scopes.size() - 1;
      int current_function_level = (scopes.size() > 0) ? scopes[scopes.size() - 1].getLevel() : 0;
      for(; i >= 0; i--){
         Var * var = scopes[i].findIdentifier(*name); 
         if(var != nullptr){
          // Check if variable is in same function (same level) or outer function
          int var_scope_level = scopes[i].getLevel();
          int levels_down;
          if(var_scope_level == current_function_level){
            // Variable is in same function, levels_down should be 0
            levels_down = 0;
          } else {
            // Variable is in outer function, calculate based on level difference
            levels_down = current_function_level - var_scope_level;
          }
          return std::make_pair(var, levels_down);
         }
      }
      return std::make_pair(nullptr, -1);
    }
    std::pair<Var*, int> findVar(std::string * name){
      std::pair<Var*, int> pairy = findIdentifier(name);
      Var * var = pairy.first;
      if(var != nullptr){
        if(var->lety == Var_type::FUNCTION){
          throw SemanticException(SemanticErrorType::FUNCTION_USED_AS_VARIABLE, SemanticErrorContext::Function(var->name));
        }
        return pairy;
      }
      throw SemanticException(SemanticErrorType::UNDECLARED_IDENTIFIER, SemanticErrorContext::Identifier(*name));
    }

    std::pair<Function*, int> findFunction(std::string * name){
      std::pair<Var*, int> pairy = findIdentifier(name);
      Var * var = pairy.first;
      int levels_down = pairy.second;
      if(var != nullptr){
        if(var->lety != Var_type::FUNCTION){
          throw SemanticException(SemanticErrorType::NOT_A_FUNCTION, SemanticErrorContext::Function(var->name));
        }
        return std::make_pair((Function *)var, levels_down);
      }
      throw SemanticException(SemanticErrorType::UNDECLARED_FUNCTION, SemanticErrorContext::Function(*name));
    }

    void addFun(FunDecNode * node, bool this_scope = false){
      Function* v = new Function(*node->name, node->type, Var_type::FUNCTION, uuids.size(), std::vector<DataType>()); 
      v->function_real_name = *node->name + "_" + std::to_string(function_counter++);
      if(scopes.size() == 1 && *node->name == "main"){
        v->function_real_name = *node->name;
        v->global = true;
      }
      else if(*node->name == "main"){
        v->function_real_name = *node->name;
        v->global = false;
      }
      for(auto& param : *node->param_list){
        v->args_types.push_back(param->type);
      }
      scopes[scopes.size() - 1].addFun(v);
      if(this_scope){
        scopes[scopes.size() - 1].setReturnType(v);
      }
      uuids.push_back(v);
      var_map[node] = std::make_pair(v, 0);
    }
    void setCurrentReturnType(FunDecNode* node){
      scopes[scopes.size() - 1].setReturnType((Function*)var_map[node].first);
    }
    void addDeclarationToNode(VarDecNode* node){
      std::pair<Var*, int> pairy = findVar(node->name);
      Var * var = pairy.first;
      int levels_down = pairy.second;
      var_map[node] = std::make_pair(var, levels_down);
    }
    void addDeclarationToNode(LetDecNode* node){
      std::pair<Var*, int> pairy = findVar(node->name);
      Var * var = pairy.first;
      int levels_down = pairy.second;
      var_map[node] = std::make_pair(var, levels_down);
    }
    void addVarToNode(IdentifierExprNode* node){
      std::pair<Var*, int> pairy = findVar(node->name);
      Var * var = pairy.first;
      int levels_down = pairy.second;
      
      var_map[node] = std::make_pair(var, levels_down);
    }
    void addFunctionToNode(FunctionCallExprNode* node){
      std::pair<Function*, int> pairy = findFunction(node->name);
      Function * var = pairy.first;
      int levels_down = pairy.second;
      var_map[node] = std::make_pair(var, levels_down);
    }
    void addReturnToNode(ReturnStmtNode* node){
      Function * function = scopes[scopes.size() - 1].getReturnType();
      var_map[node] = std::make_pair(function, 0);
    }
    void addAssignmentToNode(AssignmentStmtNode* node){
      std::pair<Var*, int> pairy = findVar(node->name);
      Var * var = pairy.first;
      int levels_down = pairy.second;
      if(var->lety == Var_type::LET){
        throw SemanticException(SemanticErrorType::VAR_ASSIGN_TO_CONSTANT, SemanticErrorContext::Identifier(var->name));
      }
      var_map[node] = std::make_pair(var, levels_down);
    }
    std::pair<Var*, int> getVar(ASTNode* node){
      return var_map[node];
    }
    void printVarMap(){
      for(auto& var : var_map){
        std::cout << "--------------------------------" << std::endl;
        std::cout << "ptr: " << var.first << std::endl;
        var.first->print(0);
        std::cout << "Name: " << var.second.first->name << std::endl;
        std::cout << "Type: " << (var.second.first->typey) << std::endl;
        std::cout << "UUID: " << var.second.first->uuid << std::endl;
        std::cout << "Levels down: " << var.second.second << std::endl;
      }
    }

  private:
    std::vector<Scope> scopes;
    std::vector<Var*> uuids;
    std::map<ASTNode*, std::pair<Var*, int>> var_map;
    int function_counter = 0;

};

#endif