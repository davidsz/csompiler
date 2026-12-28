#pragma once

struct ConstExprEvaluator {
    std::vector<Token> m_tokens;
    size_t m_pos = 0;

    long long Evaluate() {
        long long v = Parse(0, true);
        if (m_pos != m_tokens.size())
            throw SyntaxError("[Preprocessor] Unexpected token in #if");
        return v;
    }

    static int Precedence(const std::string &op) {
        if (op == "?") return 2;
        if (op == "||") return 3;
        if (op == "&&") return 4;
        if (op == "|") return 5;
        if (op == "^") return 6;
        if (op == "&") return 7;
        if (op == "==" || op == "!=") return 8;
        if (op == "<" || op == ">" || op == "<=" || op == ">=") return 9;
        if (op == "<<" || op == ">>") return 10;
        if (op == "+" || op == "-") return 11;
        if (op == "*" || op == "/" || op == "%") return 12;
        return 0;
    }

    long long Parse(int min_prec, bool eval) {
        long long left = ParseUnary(eval);
        while (m_pos < m_tokens.size() && m_tokens[m_pos].isOperator()) {
            std::string op = m_tokens[m_pos].value();
            int prec = Precedence(op);
            if (prec == 0 || prec < min_prec) break;
            m_pos++;
            if (op == "?") {
                long long a = Parse(0, eval && left);
                Expect(":");
                long long b = Parse(prec, eval && !left);
                left = left ? a : b;
            } else if (op == "&&") {
                long long r = Parse(prec + 1, eval && left);
                left = left && r;
            } else if (op == "||") {
                long long r = Parse(prec + 1, eval && !left);
                left = left || r;
            } else
                left = Apply(op, left, Parse(prec + 1, eval), eval);
        }
        return left;
    }

    long long ParseUnary(bool eval) {
        if (m_pos >= m_tokens.size())
            throw SyntaxError("[Preprocessor] Unexpected end of #if");
        const Token &t = m_tokens[m_pos++];
        if (t.isOperator()) {
            const std::string &op = t.value();
            if (op == "-") return -ParseUnary(eval);
            if (op == "+") return ParseUnary(eval);
            if (op == "!") return !ParseUnary(eval);
            if (op == "~") return ~ParseUnary(eval);
        } else if (t.isPunctator() && t.value() == "(") {
            long long v = Parse(0, eval);
            Expect(")");
            return v;
        } else if (t.isNumericLiteral())
            return std::stoll(t.value());
        else if (t.isCharLiteral())
            return t.value()[0];
        else if (t.isIdentifier() || t.value() == "false")
            return 0;
        else if (t.value() == "true")
            return 1;
        throw SyntaxError("[Preprocessor] Invalid token in #if: " + t.value());
    }

    long long Apply(const std::string &op, long long l, long long r, bool eval) {
        if (op == "*") return l * r;
        if (op == "/" || op == "%") {
            if (r == 0) {
                if (eval) throw SyntaxError("[Preprocessor] Division by zero in #if");
                return 0;
            }
            return op == "/" ? l / r : l % r;
        }
        if (op == "+") return l + r;   if (op == "-") return l - r;
        if (op == "<<") return l << r; if (op == ">>") return l >> r;
        if (op == "<") return l < r;   if (op == ">") return l > r;
        if (op == "<=") return l <= r; if (op == ">=") return l >= r;
        if (op == "==") return l == r; if (op == "!=") return l != r;
        if (op == "&") return l & r;   if (op == "^") return l ^ r;
        return l | r;
    }

    void Expect(const char *v) {
        if (m_pos >= m_tokens.size() || m_tokens[m_pos].value() != v)
            throw SyntaxError(std::string("[Preprocessor] Expected ") + v + " in #if");
        m_pos++;
    }
};
