import re

js_code = """    // --- Lexer ---
    function tokenize(source) {
        const tokens = [];
        let line = 1, i = 0, n = source.length;

        while (i < n) {
            const ch = source[i];

            // Newline
            if (ch === '\\n') {
                if (tokens.length > 0 && tokens[tokens.length - 1].type !== 'NEWLINE' && tokens[tokens.length - 1].type !== 'EOF') {
                    tokens.push({type: 'NEWLINE', value: '\\n', line});
                }
                line++; i++; continue;
            }

            // Whitespace
            if (/\\s/.test(ch)) { i++; continue; }

            // Comment
            if (source.slice(i, i+4).toLowerCase() === 'note' && (i+4 === n || /\\s/.test(source[i+4]))) {
                let startComment = i;
                i += 4;
                while (i < n && source[i] !== '\\n') i++;
                tokens.push({type: 'NOTE', value: source.slice(startComment + 5, i), line});
                continue;
            }

            // String
            if (ch === '"') {
                i++;
                let chars = [];
                while (i < n && source[i] !== '"') {
                    if (source[i] === '\\n') line++;
                    chars.push(source[i]);
                    i++;
                }
                if (i >= n) throw new LexError("Unterminated string literal.", line);
                i++; // consume '"'
                tokens.push({type: 'STRING', value: chars.join(''), line});
                continue;
            }

            // Punctuation
            const puncs = {
                '(': 'LPAREN', ')': 'RPAREN',
                '[': 'LBRACKET', ']': 'RBRACKET',
                '{': 'LBRACE', '}': 'RBRACE',
                ':': 'COLON', ',': 'COMMA', '.': 'PERIOD'
            };
            if (ch in puncs) {
                tokens.push({type: puncs[ch], value: ch, line});
                i++; continue;
            }

            // Two-character operators
            if (source.slice(i, i+2) === '==') { tokens.push({type: 'DOUBLE_EQUAL', value: '==', line}); i += 2; continue; }
            if (source.slice(i, i+2) === '!=') { tokens.push({type: 'BANG_EQUAL', value: '!=', line}); i += 2; continue; }
            if (source.slice(i, i+2) === '>=') { tokens.push({type: 'GREATER_EQUAL', value: '>=', line}); i += 2; continue; }
            if (source.slice(i, i+2) === '<=') { tokens.push({type: 'LESS_EQUAL', value: '<=', line}); i += 2; continue; }

            // Single-character operators
            const ops = {
                '=': 'EQUAL', '>': 'GREATER', '<': 'LESS',
                '+': 'PLUS', '-': 'MINUS', '*': 'STAR', '/': 'SLASH', '%': 'PERCENT'
            };
            if (ch in ops) {
                tokens.push({type: ops[ch], value: ch, line});
                i++; continue;
            }

            // Numbers
            if (/\\d/.test(ch)) {
                let start = i;
                while (i < n && /\\d/.test(source[i])) i++;
                if (i < n && source[i] === '.' && i+1 < n && /\\d/.test(source[i+1])) {
                    i++;
                    while (i < n && /\\d/.test(source[i])) i++;
                }
                tokens.push({type: 'NUMBER', value: source.slice(start, i), line});
                continue;
            }

            // Words
            if (/[a-zA-Z_]/.test(ch)) {
                let start = i;
                while (i < n && /[a-zA-Z0-9_]/.test(source[i])) i++;
                tokens.push({type: 'WORD', value: source.slice(start, i), line});
                continue;
            }

            throw new LexError(`Unexpected character '${ch}' in input.`, line);
        }

        if (tokens.length > 0 && tokens[tokens.length - 1].type === 'NEWLINE') tokens.pop();
        tokens.push({type: 'EOF', value: null, line});
        return tokens;
    }

    // --- AST Node helper ---
    const N = (type, props) => ({type, ...props});

    // --- Parser ---
    class Parser {
        constructor(tokens) {
            this.tokens = tokens;
            this.pos = 0;
        }

        current() { return this.tokens[this.pos]; }
        peek(off=0) {
            const i = this.pos + off;
            return i >= this.tokens.length ? this.tokens[this.tokens.length - 1] : this.tokens[i];
        }

        checkType(t) { return this.current().type === t; }
        checkWord(val) {
            return this.current().type === 'WORD' && this.current().value.toLowerCase() === val.toLowerCase();
        }

        advance() {
            const t = this.current();
            if (t.type !== 'EOF') this.pos++;
            return t;
        }

        expectType(t, desc) {
            const tok = this.current();
            if (tok.type !== t) {
                throw new ParseError(`I expected ${desc || t.toLowerCase()} here but found '${tok.value}'.`, tok.line);
            }
            return this.advance();
        }

        expectOp(t, desc) {
            const tok = this.current();
            if (tok.type !== t) {
                throw new ParseError(`I expected the symbol '${desc}' here.`, tok.line);
            }
            return this.advance();
        }

        expectWord(val) {
            const tok = this.current();
            if (!this.checkWord(val)) {
                throw new ParseError(`I expected the word '${val}' here but found '${tok.value}'.`, tok.line);
            }
            return this.advance();
        }

        skipNewlines() {
            while (this.checkType('NEWLINE')) this.advance();
        }

        expectNewlineOrEof() {
            if (this.checkType('NEWLINE')) {
                this.advance();
            } else if (!this.checkType('EOF')) {
                throw new ParseError(`I expected the end of a line here but found '${this.current().value}'.`, this.current().line);
            }
        }

        parseProgram() {
            const statements = [];
            this.skipNewlines();
            while (!this.checkType('EOF')) {
                const stmt = this.parseStatement();
                if (stmt) statements.push(stmt);
                this.skipNewlines();
            }
            return statements;
        }

        parseBlockUntil(endKeywords) {
            const statements = [];
            this.skipNewlines();
            while (true) {
                if (this.checkType('WORD') && endKeywords.includes(this.current().value.toLowerCase())) {
                    const ender = this.current().value.toLowerCase();
                    this.advance();
                    if (ender !== 'elseif') {
                        this.expectNewlineOrEof();
                    }
                    return [statements, ender];
                }
                if (this.checkType('EOF')) {
                    const expected = endKeywords.map(k => `"${k}"`).join(' or ');
                    throw new ParseError(`The program ended but I was still waiting for ${expected}.`, this.current().line);
                }
                const stmt = this.parseStatement();
                if (stmt) statements.push(stmt);
                this.skipNewlines();
            }
        }

        parseStatement() {
            this.skipNewlines();
            const tok = this.current();

            if (tok.type === 'NOTE') {
                this.advance();
                this.expectNewlineOrEof();
                return N('Note', {commentText: tok.value, line: tok.line});
            }

            if (tok.type !== 'WORD') {
                const expr = this.parseExpression();
                this.expectNewlineOrEof();
                return N('ExpressionStatement', {expr, line: tok.line});
            }

            const w = tok.value.toLowerCase();
            if (w === 'set') {
                const line = tok.line; this.advance();
                const nameTok = this.expectType('WORD', 'variable name');
                this.expectOp('EQUAL', '=');
                const val = this.parseExpression();
                this.expectNewlineOrEof();
                return N('Set', {name: nameTok.value, value: val, line});
            }
            if (w === 'increase') {
                const line = tok.line; this.advance();
                const nameTok = this.expectType('WORD', 'variable name');
                this.expectWord('by');
                const val = this.parseExpression();
                this.expectNewlineOrEof();
                return N('Increase', {name: nameTok.value, value: val, line});
            }
            if (w === 'decrease') {
                const line = tok.line; this.advance();
                const nameTok = this.expectType('WORD', 'variable name');
                this.expectWord('by');
                const val = this.parseExpression();
                this.expectNewlineOrEof();
                return N('Decrease', {name: nameTok.value, value: val, line});
            }
            if (w === 'show' || w === 'print') {
                const line = tok.line; this.advance();
                this.expectOp('LPAREN', '(');
                const val = this.parseExpression();
                this.expectOp('RPAREN', ')');
                this.expectNewlineOrEof();
                return N('Show', {value: val, line});
            }
            if (w === 'ask') {
                const line = tok.line; this.advance();
                const nameTok = this.expectType('WORD', 'variable name');
                this.expectNewlineOrEof();
                return N('Ask', {name: nameTok.value, line});
            }
            if (w === 'if') {
                const line = tok.line; this.advance();
                const condition = this.parseExpression();
                this.expectNewlineOrEof();
                let [thenBody, ender] = this.parseBlockUntil(['elseif', 'else', 'end']);

                const elseIfClauses = [];
                let elseBody = [];

                while (ender === 'elseif') {
                    const elifLine = this.current().line;
                    const elifCond = this.parseExpression();
                    this.expectNewlineOrEof();
                    let [elifBody, nextEnder] = this.parseBlockUntil(['elseif', 'else', 'end']);
                    elseIfClauses.push(N('OtherwiseIfClause', {condition: elifCond, body: elifBody, line: elifLine}));
                    ender = nextEnder;
                }

                if (ender === 'else') {
                    let [ebody, _] = this.parseBlockUntil(['end']);
                    elseBody = ebody;
                }

                return N('If', {condition, thenBody, elseBody, elseIfClauses, line});
            }
            if (w === 'while') {
                const line = tok.line; this.advance();
                const condition = this.parseExpression();
                this.expectNewlineOrEof();
                const [body, _] = this.parseBlockUntil(['end']);
                return N('While', {condition, body, line});
            }
            if (w === 'for') {
                const line = tok.line; this.advance();
                const itemTok = this.expectType('WORD', 'variable name');
                this.expectWord('in');
                const listExpr = this.parseExpression();
                this.expectNewlineOrEof();
                const [body, _] = this.parseBlockUntil(['end']);
                return N('ForEach', {itemName: itemTok.value, listExpr, body, line});
            }
            if (w === 'function') {
                const line = tok.line; this.advance();
                const nameTok = this.expectType('WORD', 'function name');
                this.expectOp('LPAREN', '(');
                const params = [];
                if (!this.checkType('RPAREN')) {
                    params.push(this.expectType('WORD', 'parameter name').value);
                    while (this.checkType('COMMA')) {
                        this.advance();
                        params.push(this.expectType('WORD', 'parameter name').value);
                    }
                }
                this.expectOp('RPAREN', ')');
                this.expectNewlineOrEof();
                const [body, _] = this.parseBlockUntil(['end']);
                return N('Define', {name: nameTok.value, params, body, line});
            }
            if (w === 'return') {
                const line = tok.line; this.advance();
                const val = this.parseExpression();
                this.expectNewlineOrEof();
                return N('GiveBack', {value: val, line});
            }
            if (w === 'add') {
                const line = tok.line; this.advance();
                const val = this.parseExpression();
                this.expectWord('to');
                const nameTok = this.expectType('WORD', 'variable name');
                this.expectNewlineOrEof();
                return N('AddToList', {listName: nameTok.value, value: val, line});
            }

            // Fallback: expression statement
            const expr = this.parseExpression();
            this.expectNewlineOrEof();
            return N('ExpressionStatement', {expr, line: tok.line});
        }

        parseExpression() {
            return this.parseLogicalOr();
        }

        parseLogicalOr() {
            let left = this.parseLogicalAnd();
            while (this.checkType('WORD') && this.current().value.toLowerCase() === 'or') {
                this.advance();
                const right = this.parseLogicalAnd();
                left = N('BinaryOp', {op: 'or', left, right, line: left.line});
            }
            return left;
        }

        parseLogicalAnd() {
            let left = this.parseEquality();
            while (this.checkType('WORD') && this.current().value.toLowerCase() === 'and') {
                this.advance();
                const right = this.parseEquality();
                left = N('BinaryOp', {op: 'and', left, right, line: left.line});
            }
            return left;
        }

        parseEquality() {
            let left = this.parseComparison();
            while (this.checkType('DOUBLE_EQUAL') || this.checkType('BANG_EQUAL')) {
                const opTok = this.advance();
                const right = this.parseComparison();
                const op = opTok.type === 'DOUBLE_EQUAL' ? 'equal' : 'not_equal';
                left = N('BinaryOp', {op, left, right, line: left.line});
            }
            return left;
        }

        parseComparison() {
            let left = this.parseTerm();
            const ops = {
                'GREATER': 'greater',
                'LESS': 'less',
                'GREATER_EQUAL': 'at_least',
                'LESS_EQUAL': 'at_most'
            };
            while (this.current().type in ops) {
                const opTok = this.advance();
                const right = this.parseTerm();
                left = N('BinaryOp', {op: ops[op_tok.type], left, right, line: left.line});
            }
            return left;
        }

        parseTerm() {
            let left = this.parseFactor();
            while (this.checkType('PLUS') || this.checkType('MINUS')) {
                const opTok = this.advance();
                const right = this.parseFactor();
                const op = opTok.type === 'PLUS' ? 'add' : 'subtract';
                left = N('BinaryOp', {op, left, right, line: left.line});
            }
            return left;
        }

        parseFactor() {
            let left = this.parseUnary();
            while (this.checkType('STAR') || this.checkType('SLASH') || this.checkType('PERCENT')) {
                const opTok = this.advance();
                const right = this.parseUnary();
                const op = {
                    'STAR': 'multiply',
                    'SLASH': 'divide',
                    'PERCENT': 'modulo'
                }[opTok.type];
                left = N('BinaryOp', {op, left, right, line: left.line});
            }
            return left;
        }

        parseUnary() {
            if (this.checkType('WORD') && this.current().value.toLowerCase() === 'not') {
                const line = this.current().line; this.advance();
                const operand = this.parseUnary();
                return N('UnaryOp', {op: 'not', operand, line});
            }
            if (this.checkType('MINUS')) {
                const line = this.current().line; this.advance();
                const operand = this.parseUnary();
                return N('UnaryOp', {op: 'negative', operand, line});
            }
            return this.parsePrimary();
        }

        parsePrimary() {
            const tok = this.current();

            if (tok.type === 'NUMBER') {
                this.advance();
                return N('Number', {value: Number(tok.value), line: tok.line});
            }

            if (tok.type === 'STRING') {
                this.advance();
                return N('Text', {value: tok.value, line: tok.line});
            }

            if (tok.type === 'WORD') {
                const lower = tok.value.toLowerCase();
                if (lower === 'true') { this.advance(); return N('Boolean', {value: true, line: tok.line}); }
                if (lower === 'false') { this.advance(); return N('Boolean', {value: false, line: tok.line}); }
                if (lower === 'null' || lower === 'none') { this.advance(); return N('Boolean', {value: null, line: tok.line}); }

                this.advance();
                // function call check
                if (this.checkType('LPAREN')) {
                    this.advance();
                    const args = [];
                    if (!this.checkType('RPAREN')) {
                        args.push(this.parseExpression());
                        while (this.checkType('COMMA')) {
                            this.advance();
                            args.push(this.parseExpression());
                        }
                    }
                    this.expectOp('RPAREN', ')');
                    return N('CallExpr', {name: tok.value, args, line: tok.line});
                }
                return N('Var', {name: tok.value, line: tok.line});
            }

            if (tok.type === 'LPAREN') {
                this.advance();
                const expr = this.parseExpression();
                this.expectOp('RPAREN', ')');
                return expr;
            }

            if (tok.type === 'LBRACKET') {
                this.advance();
                const items = [];
                if (!this.checkType('RBRACKET')) {
                    items.push(this.parseExpression());
                    while (this.checkType('COMMA')) {
                        this.advance();
                        items.push(this.parseExpression());
                    }
                }
                this.expectOp('RBRACKET', ']');
                return N('List', {items, line: tok.line});
            }

            if (tok.type === 'LBRACE') {
                this.advance();
                const keys = [];
                const values = [];
                if (!this.checkType('RBRACE')) {
                    const key = this.parseExpression();
                    this.expectOp('COLON', ':');
                    const val = this.parseExpression();
                    keys.push(key);
                    values.push(val);
                    while (this.checkType('COMMA')) {
                        this.advance();
                        const nextKey = this.parseExpression();
                        this.expectOp('COLON', ':');
                        const nextVal = this.parseExpression();
                        keys.push(nextKey);
                        values.push(nextVal);
                    }
                }
                this.expectOp('RBRACE', '}');
                return N('Map', {keys, values, line: tok.line});
            }

            throw new ParseError(`Unexpected token '${tok.value}' in expression.`, tok.line);
        }
    }

    // --- Interpreter ---
    class ReturnSignal { constructor(v) { this.value = v; } }

    class Environment {
        constructor(parent=null) { this.vars={}; this.parent=parent; }
        get(name, line) {
            let e=this;
            while(e) { if(name in e.vars) return e.vars[name]; e=e.parent; }
            throw new IparRuntimeError(`I don't know what '${name}' is.`, line);
        }
        set(name, val) { this.vars[name]=val; }
        update(name, val, line) {
            let e=this;
            while(e) { if(name in e.vars) { e.vars[name]=val; return; } e=e.parent; }
            throw new IparRuntimeError(`I don't know what '${name}' is.`, line);
        }
    }

    class Interpreter {
        constructor(outputFn, inputFn) {
            this.globalEnv = new Environment();
            this.functions = {};
            this.outputFn = outputFn;
            this.inputFn = inputFn;
            this.stepCount = 0;
            this.maxSteps = 100000;
        }

        _checkSteps() {
            if(++this.stepCount > this.maxSteps)
                throw new IparRuntimeError('Program exceeded maximum step count (possible infinite loop).');
        }

        stringify(v, quoteStrings=false) {
            if(v === null) return 'null';
            if(typeof v === 'boolean') return v ? 'true' : 'false';
            if(typeof v === 'string') return quoteStrings ? `"${v}"` : v;
            if(typeof v === 'number') return String(v);
            if(Array.isArray(v)) {
                return '[' + v.map(x => this.stringify(x, true)).join(', ') + ']';
            }
            if(typeof v === 'object') {
                const items = [];
                for (const k of Object.keys(v)) {
                    items.push(`"${k}": ${this.stringify(v[k], true)}`);
                }
                return '{' + items.join(', ') + '}';
            }
            return String(v);
        }

        async run(stmts) {
            for(const s of stmts) await this.exec(s, this.globalEnv);
        }

        async exec(stmt, env) {
            this._checkSteps();
            switch(stmt.type) {
                case 'Set': env.set(stmt.name, await this.eval(stmt.value, env)); break;
                case 'Increase': {
                    const cur=env.get(stmt.name, stmt.line);
                    const amt=await this.eval(stmt.value, env);
                    this._requireNums(cur, amt, stmt.line, 'increase');
                    env.update(stmt.name, cur+amt, stmt.line);
                    break;
                }
                case 'Decrease': {
                    const cur=env.get(stmt.name, stmt.line);
                    const amt=await this.eval(stmt.value, env);
                    this._requireNums(cur, amt, stmt.line, 'decrease');
                    env.update(stmt.name, cur-amt, stmt.line);
                    break;
                }
                case 'Show': this.outputFn(this.stringify(await this.eval(stmt.value, env))); break;
                case 'Ask': {
                    const raw = await this.inputFn(stmt.name);
                    env.set(stmt.name, this._parseInput(raw));
                    break;
                }
                case 'If': {
                    const c=await this.eval(stmt.condition, env);
                    this._requireBool(c, stmt.line, "an 'if' condition");
                    if(c) { for(const s of stmt.thenBody) await this.exec(s, env); break; }
                    let matched = false;
                    for(const clause of (stmt.elseIfClauses || [])) {
                        const ec = await this.eval(clause.condition, env);
                        this._requireBool(ec, clause.line, "an 'elseif' condition");
                        if(ec) { for(const s of clause.body) await this.exec(s, env); matched = true; break; }
                    }
                    if(!matched) { for(const s of stmt.elseBody) await this.exec(s, env); }
                    break;
                }
                case 'While':
                    while(true) {
                        const c=await this.eval(stmt.condition, env);
                        this._requireBool(c, stmt.line, "a 'while' condition");
                        if(!c) break;
                        for(const s of stmt.body) await this.exec(s, env);
                    }
                    break;
                case 'Repeat': {
                    const n=await this.eval(stmt.count, env);
                    if(typeof n!=='number' || typeof n==='boolean')
                        throw new IparRuntimeError("A 'repeat' count must be a number.", stmt.line);
                    for(let i=0;i<Math.floor(n);i++)
                        for(const s of stmt.body) await this.exec(s, env);
                    break;
                }
                case 'ForEach': {
                    const col=await this.eval(stmt.listExpr, env);
                    if(!Array.isArray(col))
                        throw new IparRuntimeError("'for' loop needs a list.", stmt.line);
                    for(const item of col) {
                        env.set(stmt.itemName, item);
                        for(const s of stmt.body) await this.exec(s, env);
                    }
                    break;
                }
                case 'Define': this.functions[stmt.name]=stmt; break;
                case 'GiveBack': throw new ReturnSignal(await this.eval(stmt.value, env));
                case 'AddToList': {
                    const lst=env.get(stmt.listName, stmt.line);
                    if(!Array.isArray(lst))
                        throw new IparRuntimeError(`'${stmt.listName}' isn't a list.`, stmt.line);
                    lst.push(await this.eval(stmt.value, env));
                    break;
                }
                case 'ExpressionStatement': {
                    await this.eval(stmt.expr, env);
                    break;
                }
            }
        }

        async callFn(name, argExprs, callerEnv, line) {
            if(!(name in this.functions))
                throw new IparRuntimeError(`I don't know a function called '${name}'.`, line);
            const def=this.functions[name];
            if(argExprs.length!==def.params.length)
                throw new IparRuntimeError(`'${name}' expects ${def.params.length} value(s) but got ${argExprs.length}.`, line);
            const callEnv=new Environment(this.globalEnv);
            for(let i=0;i<def.params.length;i++)
                callEnv.set(def.params[i], await this.eval(argExprs[i], callerEnv));
            try {
                for(const s of def.body) await this.exec(s, callEnv);
            } catch(e) {
                if(e instanceof ReturnSignal) return e.value;
                throw e;
            }
            return null;
        }

        async eval(node, env) {
            this._checkSteps();
            switch(node.type) {
                case 'Number': return node.value;
                case 'Text': return node.value;
                case 'Boolean': return node.value;
                case 'List': { const items=[]; for(const i of node.items) items.push(await this.eval(i, env)); return items; }
                case 'Map': {
                    const res = {};
                    for(let i=0; i<node.keys.length; i++) {
                        const k = await this.eval(node.keys[i], env);
                        if(typeof k !== 'string') throw new IparRuntimeError("Map keys must be strings.", node.line);
                        res[k] = await this.eval(node.values[i], env);
                    }
                    return res;
                }
                case 'Var': return env.get(node.name, node.line);
                case 'CallExpr': {
                    const nameLower = node.name.toLowerCase();
                    if (nameLower === 'print' || nameLower === 'show') {
                        const vals = [];
                        for (const arg of node.args) vals.push(await this.eval(arg, env));
                        this.outputFn(vals.map(v => this.stringify(v, false)).join(' '));
                        return null;
                    }
                    if (nameLower === 'input') {
                        let prompt = '';
                        if (node.args.length > 0) {
                            prompt = this.stringify(await this.eval(node.args[0], env), false);
                        }
                        const raw = await this.inputFn(prompt);
                        return this._parseInput(raw);
                    }
                    if (nameLower === 'length') {
                        if (node.args.length === 0) throw new IparRuntimeError("length() expects 1 argument.", node.line);
                        const v = await this.eval(node.args[0], env);
                        if (typeof v === 'string' || Array.isArray(v)) return v.length;
                        if (typeof v === 'object' && v !== null) return Object.keys(v).length;
                        throw new IparRuntimeError("length() works on strings, lists, or maps.", node.line);
                    }
                    if (nameLower === 'type') {
                        if (node.args.length === 0) throw new IparRuntimeError("type() expects 1 argument.", node.line);
                        const v = await this.eval(node.args[0], env);
                        if (v === null) return 'null';
                        if (typeof v === 'boolean') return 'boolean';
                        if (typeof v === 'number') return 'number';
                        if (typeof v === 'string') return 'string';
                        if (Array.isArray(v)) return 'list';
                        if (typeof v === 'object') return 'map';
                        return 'unknown';
                    }
                    return await this.callFn(node.name, node.args, env, node.line);
                }
                case 'UnaryOp': {
                    const v=await this.eval(node.operand, env);
                    if(node.op==='not') { this._requireBool(v, node.line, "'not'"); return !v; }
                    if(node.op==='negative') {
                        if(typeof v!=='number') throw new IparRuntimeError("Negative sign needs a number.", node.line);
                        return -v;
                    }
                    break;
                }
                case 'BinaryOp': {
                    const {op} = node;
                    if(op==='and') {
                        const l=await this.eval(node.left, env);
                        this._requireBool(l, node.line, "'and'");
                        if(!l) return false;
                        const r=await this.eval(node.right, env);
                        this._requireBool(r, node.line, "'and'");
                        return r;
                    }
                    if(op==='or') {
                        const l=await this.eval(node.left, env);
                        this._requireBool(l, node.line, "'or'");
                        if(l) return true;
                        const r=await this.eval(node.right, env);
                        this._requireBool(r, node.line, "'or'");
                        return r;
                    }
                    const l=await this.eval(node.left, env);
                    const r=await this.eval(node.right, env);
                    if(op==='equal') return l===r;
                    if(op==='not_equal') return l!==r;
                    if(['greater','less','at_least','at_most'].includes(op)) {
                        this._requireNums(l, r, node.line, 'compare');
                        if(op==='greater') return l>r;
                        if(op==='less') return l<r;
                        if(op==='at_least') return l>=r;
                        return l<=r;
                    }
                    if(['add','subtract','multiply','divide','modulo'].includes(op)) {
                        if (op === 'add') {
                            if (typeof l === 'string' || typeof r === 'string') {
                                return this.stringify(l) + this.stringify(r);
                            }
                            this._requireNums(l, r, node.line, 'addition');
                            return l + r;
                        }
                        this._requireNums(l, r, node.line, op);
                        if(op==='subtract') return l-r;
                        if(op==='multiply') return l*r;
                        if(op==='divide') {
                            if(r===0) throw new IparRuntimeError("I can't divide by zero.", node.line);
                            return l/r;
                        }
                        if(r===0) throw new IparRuntimeError("I can't divide by zero.", node.line);
                        return l%r;
                    }
                    break;
                }
            }
            throw new IparRuntimeError('Internal error: unknown node type.', node?.line);
        }

        _requireBool(v, line, what) {
            if(typeof v!=='boolean')
                throw new IparRuntimeError(`${what} needs a true or false value.`, line);
        }
        _requireNums(l, r, line, what) {
            if(typeof l!=='number' || typeof r!=='number')
                throw new IparRuntimeError(`'${what}' needs two numbers.`, line);
        }
        _parseInput(raw) {
            raw=raw.trim();
            if(raw.toLowerCase()==='true') return true;
            if(raw.toLowerCase()==='false') return false;
            if(raw.toLowerCase()==='null' || raw.toLowerCase()==='none') return null;
            const n=Number(raw);
            if(!isNaN(n) && raw!=='') return n;
            return raw;
        }
    }

    // ================================================================
    // UI wiring
    // ================================================================
    const editorEl = document.getElementById('editor');
    const outputEl = document.getElementById('output');
    const statusEl = document.getElementById('status-badge');
    const inputOverlay = document.getElementById('input-overlay');
    const inputField = document.getElementById('input-field');
    const inputPrompt = document.getElementById('input-prompt');
    let inputResolver = null;

    function addOutputLine(text, cls='') {
        const span = document.createElement('span');
        span.className = 'output-line' + (cls ? ' '+cls : '');
        span.textContent = text;
        outputEl.appendChild(span);
        outputEl.appendChild(document.createTextNode('\\n'));
        outputEl.scrollTop = outputEl.scrollHeight;
    }

    function clearOutput() {
        outputEl.innerHTML = '';
        statusEl.textContent = 'ready';
        statusEl.style.color = 'var(--text-muted)';
    }

    function requestInput(varName) {
        return new Promise(resolve => {
            inputPrompt.textContent = `The program is asking for "${varName}":`;
            inputField.value = '';
            inputOverlay.classList.add('active');
            inputField.focus();
            inputResolver = resolve;
        });
    }

    function submitInput() {
        if(inputResolver) {
            const val = inputField.value;
            inputOverlay.classList.remove('active');
            addOutputLine(`> ${val}`, 'system');
            inputResolver(val);
            inputResolver = null;
        }
    }

    inputField.addEventListener('keydown', e => {
        if(e.key==='Enter') { e.preventDefault(); submitInput(); }
    });

    async function runProgram() {
        clearOutput();
        statusEl.textContent = 'running…';
        statusEl.style.color = 'var(--accent-cyan)';
        const source = editorEl.value;
        try {
            const tokens = tokenize(source);
            const parser = new Parser(tokens);
            const program = parser.parseProgram();
            const interp = new Interpreter(
                text => addOutputLine(text),
                varName => requestInput(varName),
            );
            await interp.run(program);
            statusEl.textContent = '✓ done';
            statusEl.style.color = 'var(--accent-green)';
        } catch(e) {
            if(e instanceof IparError) {
                addOutputLine(e.message, 'error');
                statusEl.textContent = '✗ error';
                statusEl.style.color = 'var(--accent-rose)';
            } else {
                addOutputLine('Internal error: ' + e.message, 'error');
                statusEl.textContent = '✗ error';
                statusEl.style.color = 'var(--accent-rose)';
                throw e;
            }
        }
    }

    // Ctrl/Cmd + Enter to run
    document.addEventListener('keydown', e => {
        if((e.metaKey || e.ctrlKey) && e.key === 'Enter') {
            e.preventDefault();
            runProgram();
        }
    });

    // Example programs
    const EXAMPLES = {
        hello:
`Note Hello World in IPAR.

Show("Hello, World.")`,

        greet_count:
`Note this program greets the user and counts to five.

Function greet(name)
    Show("Hello there")
    Show(name)
    Return "done"
End

Set username = "Ayush"
Show(greet(username))

Set counter = 0
While counter < 5
    Set counter = counter + 1
    Show(counter)
End

Set age = 20
If age > 18
    Show("You are an adult.")
Else
    Show("You are a minor.")
End

Function add(first, second)
    Return first + second
End

Set sum = add(4, 7)
Show(sum)`,

        factorial:
`Note Recursive factorial.

Function factorial(n)
    If n <= 1
        Return 1
    End
    Return n * factorial(n - 1)
End

Set result = factorial(10)
Show("Factorial of 10 is", result)`,

        fizzbuzz:
`Note FizzBuzz in IPAR.

Set i = 1
While i <= 30
    Set fizz = (i % 3 == 0)
    Set buzz = (i % 5 == 0)

    If fizz and buzz
        Show("FizzBuzz")
    ElseIf fizz
        Show("Fizz")
    ElseIf buzz
        Show("Buzz")
    Else
        Show(i)
    End

    Set i = i + 1
End`,

        string_ops:
`Note String operations demo.

Set greeting = "Hello"
Set name = "World"
Show(greeting + name)

Show("The length of greeting is", length(greeting))

Set colors = [1, 2, 3, 4, 5]
Show("The list has this many items", length(colors))`,

        input_demo:
`Note Interactive input demo.

Set name = Input("What is your name?")
Show("Hello", name)

Set age = Input("How old are you?")
If age >= 18
    Show("You are an adult.")
Else
    Show("You are a minor.")
End`,
    };
"""

with open("playground.html", "r") as f:
    html = f.read()

# Replace the text from '// --- Lexer ---' down to 'const EXAMPLES = {' blocks
# We search for the pattern '// --- Lexer ---' down to 'function loadExample(key) {'
pattern = r"// --- Lexer ---.*function loadExample\(key\) \{"
matched = re.search(pattern, html, re.DOTALL)
if matched:
    print("Found matching script block to replace.")
    replacement = js_code + "\n\n    function loadExample(key) {"
    new_html = html.replace(matched.group(0), replacement)
    with open("playground.html", "w") as f:
        f.write(new_html)
    print("playground.html successfully updated.")
else:
    print("Error: Could not locate script range in playground.html.")
