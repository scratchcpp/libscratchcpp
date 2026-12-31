// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <scratchcpp/compiler.h>
#include <test_export.h>
#include <unordered_map>
#include <functional>
#include <sstream>

#include "cppnamedidentifier.h"
#include "cppconstidentifier.h"
#include "cppcodestream.h"
#include "cppexpression.h"
#include "cppobjectpointer.h"

namespace libscratchcpp
{

class CppValue;
struct CppInstruction;

class LIBSCRATCHCPP_TEST_EXPORT CppCodeGenerator
{
    public:
        enum class Header
        {
            Limits,
            Cmath,
            Cstdint,
            Cstring,
            Value,
            StringPtr,
            StringFunctions,
            StringPool,
            ValueData,
            ValueFunctions,
            Functions,
            OwnedValue,
            ExecutionContext,
            Target,
            List
        };

        explicit CppCodeGenerator(Target *target = nullptr);
        ~CppCodeGenerator();

        CppIdentifier::Type getType(Compiler::StaticType type) const;

        const CppIdentifier *castValue(CppValue *value, Compiler::StaticType targetType);

        const CppNamedIdentifier *castStringValue(CppValue *value);
        const CppNamedIdentifier *createStringResult(CppValue *value);

        void visitValue(CppValue *value, const std::function<void(Compiler::StaticType, const CppExpression &)> &visitor);
        void emitIfElse(const CppExpression &condition, const std::function<void()> &ifTrue, const std::function<void()> &ifFalse);

        void beginIf(const CppExpression &condition);
        void beginElse();
        void beginWhile(const CppExpression &condition);
        void endBlock();
        void emitStop(bool threadStop = false);
        void emitInvalidateTarget();

        void setCodeType(Compiler::CodeType codeType, CppValue *returnValue = nullptr);
        void setGeneratedName(const std::string &className, const std::string &fileName);
        bool hasIdentifier(CppValue *value) const { return m_identifiers.find(value) != m_identifiers.cend(); }

        std::string finalize(const std::string &headerName = "");
        const std::string &generatedFileName();
        const std::string &generatedClassDeclaration() const { return m_generatedClassDeclaration; }

        void createCall(const std::string &name, bool ctxArg, bool targetArg, const std::vector<const CppIdentifier *> &args);
        void createCall(const std::string &name, CppIdentifier::Type retType, CppValue *retValue, bool ctxArg, bool targetArg, const std::vector<const CppIdentifier *> &args);

        void includeHeader(Header header);
        const CppNamedIdentifier *getNamedIdentifier(CppValue *value, CppIdentifier::Type type, const std::string &name, bool isMutable, bool isReference = false);

        CppExpression expression(const CppIdentifier *identifier);
        CppExpression contextExpression();

        struct ListStorage
        {
                const CppNamedIdentifier *ptr = nullptr;
                const CppNamedIdentifier *dataPtr = nullptr;
                const CppNamedIdentifier *sizePtr = nullptr;
                const CppNamedIdentifier *allocatedSizePtr = nullptr;
                const CppNamedIdentifier *size = nullptr;
                const CppNamedIdentifier *types = nullptr;

                CppExpression call(const std::string &method, std::vector<CppExpression> args = {}) const;
                CppExpression data() const;
                CppExpression runtimeSize() const;
                CppExpression length() const;
        };

        const ListStorage &listStorage(List *list) const { return m_lists.at(list); }
        void reloadLists();
        void prepareVariables(CppInstruction *first, bool warp);
        void syncVariables();
        void reloadVariables();
        void emitYield();
        void emitVariableWrite(Variable *variable, Compiler::StaticType dstType, CppValue *value, Compiler::StaticType valueType);
        void emitVariableRead(Variable *variable, CppValue *result);

        void emitValueStore(const CppNamedIdentifier *dst, Compiler::StaticType dstType, CppValue *value, Compiler::StaticType valueType);
        void emitValueRead(CppValue *result, const CppNamedIdentifier *src, Compiler::StaticType sourceTypes = Compiler::StaticType::Unknown);
        const CppNamedIdentifier *createOwnedValue(CppValue *value, const std::string &name);
        void emitStatement(const CppExpression &expression);
        void emitAssignment(const CppNamedIdentifier *dst, const CppExpression &expression);
        void emitAssignment(const CppExpression &dst, const CppExpression &expression);
        const CppNamedIdentifier *createTemporary(CppIdentifier::Type type, const std::string &name, const CppExpression &expression);

    private:
        struct VariableStorage
        {
                const CppNamedIdentifier *runtime = nullptr;
                const CppNamedIdentifier *stack = nullptr;
                const CppNamedIdentifier *changed = nullptr;
        };

        void prepareList(List *list);
        const CppNamedIdentifier *variablePointer(Variable *variable);

        enum class FuncParam
        {
            Context,
            Target,
            TargetVariables,
            TargetLists
        };

        void createCall(const std::string &name, const CppNamedIdentifier *strRet, bool ctxArg, bool targetArg, const std::vector<const CppIdentifier *> &args);
        std::vector<const CppIdentifier *> prepareCallArgs(const std::string &name, const std::vector<const CppIdentifier *> &args);
        void addFunctionDeclaration(const std::string &name, CppIdentifier::Type returnType, bool stringReturn, bool voidReturn, bool ctxArg, bool targetArg, const std::vector<const CppIdentifier *> &args);

        const CppNamedIdentifier *getParam(FuncParam param);
        const CppIdentifier *getIdentifier(CppValue *value);
        const CppNamedIdentifier *createNamedIdentifier(CppIdentifier::Type type, const std::string &name, bool isMutable);
        const CppIdentifier *addPointerValue(CppValue *value, const CppObjectPointerDescriptor &descriptor);
        std::string getNewIdentifierName(const std::string &name);
        void visitType(const CppNamedIdentifier *value, Compiler::StaticType types, const std::function<void(Compiler::StaticType)> &visitor);
        void emitTypedStore(const CppNamedIdentifier *dst, Compiler::StaticType dstTypes, Compiler::StaticType type, const CppExpression &value);
        void ensureScriptName();
        void beginBlock(const std::string &keyword, const CppExpression &condition);

        inline bool identifierExists(CppValue *value) const { return m_identifiers.find(value) != m_identifiers.cend(); }

        const CppNamedIdentifier *addStringAlloca();
        void addArrayElement(const CppNamedIdentifier *array, size_t index);
        const CppNamedIdentifier *getValueDataIdentifier(CppValue *value);
        const CppConstIdentifier *castConstValue(const Value &value, Compiler::StaticType targetType);
        const CppNamedIdentifier *castRawValue(CppValue *value, Compiler::StaticType targetType);
        const CppNamedIdentifier *createValue(CppValue *value);

        std::string toExpression(const CppIdentifier *identifier);
        std::string toCppConstant(const Value &value);
        std::string toCppDouble(double value);
        static std::string escapeCppString(const std::string &str);

        static const std::unordered_map<Compiler::StaticType, CppIdentifier::Type> m_valueTypeMap;
        static const std::unordered_map<Header, std::string> m_headers;
        static const std::unordered_map<FuncParam, CppNamedIdentifier> m_funcParams;

        Target *m_target;
        bool m_warp = false;
        const CppNamedIdentifier *m_targetValid = nullptr;
        std::unordered_map<Variable *, VariableStorage> m_variables;
        std::unordered_map<List *, ListStorage> m_lists;
        CppCodeStream m_codeStream;

        std::unordered_map<CppValue *, std::shared_ptr<CppIdentifier>> m_identifiers;
        std::unordered_set<const CppIdentifier *> m_ownedValues;
        std::unordered_map<std::string, std::string> m_functionDeclarations;
        std::unordered_map<CppValue *, const CppNamedIdentifier *> m_valueDataIdentifiers;
        std::unordered_map<std::string, unsigned int> m_identifierNameCounts;
        std::unordered_set<Header> m_includedHeaders;
        std::vector<std::shared_ptr<CppIdentifier>> m_internalIdentifiers;
        std::vector<std::shared_ptr<CppConstIdentifier>> m_constants;
        std::vector<CppObjectPointerDescriptor> m_objectPointers;
        std::string m_scriptName;
        std::string m_generatedFileName;
        std::string m_generatedClassDeclaration;
        Compiler::CodeType m_codeType = Compiler::CodeType::Script;
        CppValue *m_returnValue = nullptr;

        CppNamedIdentifier m_stringArray;
        std::vector<std::shared_ptr<CppNamedIdentifier>> m_strings;
};

} // namespace libscratchcpp
