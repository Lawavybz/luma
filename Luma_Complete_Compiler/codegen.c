#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1024
#define LINE_SIZE 4096
#define FRAME_SIZE 8192

typedef struct { char name[128], scope[128], type[16]; int offset; } Symbol;
typedef struct { char text[512], label[32]; } StringLiteral;
static Symbol symbols[MAX_ITEMS]; static int symbol_count;
static StringLiteral strings[MAX_ITEMS]; static int string_count;
static char lines[MAX_ITEMS][LINE_SIZE]; static int line_count;
static int failed;

static char *trim(char *s) {
    while (isspace((unsigned char)*s)) ++s;
    size_t n = strlen(s);
    while (n && isspace((unsigned char)s[n-1])) s[--n] = '\0';
    return s;
}
static int starts(const char *s, const char *p) { return strncmp(s,p,strlen(p)) == 0; }
static int is_literal(const char *s) { return s[0] == '"'; }
static int parse_binary(const char *s,char *left,size_t lc,char *op,size_t oc,char *right,size_t rc) {
    const char *p=s; size_t n=0;
    while(isspace((unsigned char)*p))++p;
    if(*p=='"') { left[n++]=*p++; while(*p&&n+2<lc){left[n++]=*p;if(*p++=='"'&&(n<2||left[n-2]!='\\'))break;} }
    else while(*p&&!isspace((unsigned char)*p)&&n+1<lc)left[n++]=*p++;
    left[n]='\0'; while(isspace((unsigned char)*p))++p;
    n=0; while(*p&&!isspace((unsigned char)*p)&&n+1<oc)op[n++]=*p++;op[n]='\0';
    while(isspace((unsigned char)*p)) ++p;
    n=0;
    if(*p=='"') { right[n++]=*p++; while(*p&&n+2<rc){right[n++]=*p;if(*p++=='"'&&(n<2||right[n-2]!='\\'))break;} }
    else while(*p&&!isspace((unsigned char)*p)&&n+1<rc)right[n++]=*p++;
    right[n]='\0'; while(isspace((unsigned char)*p))++p;
    return left[0]&&op[0]&&right[0]&&!*p;
}
static int valid_id(const char *s) {
    if (!(isalpha((unsigned char)*s) || *s=='_' || *s=='$')) return 0;
    for (++s; *s; ++s) if (!(isalnum((unsigned char)*s) || *s=='_' || *s=='$')) return 0;
    return 1;
}
static int find_symbol(const char *name, const char *scope) {
    for (int i=0;i<symbol_count;i++) if (!strcmp(symbols[i].name,name) && !strcmp(symbols[i].scope,scope)) return i;
    return -1;
}
static int add_symbol(const char *name,const char *scope,const char *type) {
    int i=find_symbol(name,scope); if (i>=0) { if (type && *type) snprintf(symbols[i].type,sizeof symbols[i].type,"%s",type); return i; }
    if (!valid_id(name) || symbol_count>=MAX_ITEMS) { fprintf(stderr,"codegen: invalid/too many symbols: %s\n",name); failed=1; return -1; }
    i=symbol_count++; snprintf(symbols[i].name,sizeof symbols[i].name,"%s",name); snprintf(symbols[i].scope,sizeof symbols[i].scope,"%s",scope);
    snprintf(symbols[i].type,sizeof symbols[i].type,"%s",type&&*type?type:"num"); symbols[i].offset=8*(i+1); return i;
}
static int string_index(const char *literal) {
    for (int i=0;i<string_count;i++) if (!strcmp(strings[i].text,literal)) return i;
    if (string_count>=MAX_ITEMS) { failed=1; return -1; }
    int n=string_count++; snprintf(strings[n].text,sizeof strings[n].text,"%s",literal); snprintf(strings[n].label,sizeof strings[n].label,".LC%d",n); return n;
}
static void collect_literal(const char *s) { if (is_literal(s)) (void)string_index(s); }
static const char *symbol_type(const char *name,const char *scope) {
    int i=find_symbol(name,scope); if (i<0) i=find_symbol(name,"main"); return i<0?"num":symbols[i].type;
}
static const char *operand_type(const char *s,const char *scope) { return is_literal(s)?"text":symbol_type(s,scope); }

static void pass_one(void) {
    char scope[128]="main";
    for (int i=0;i<line_count;i++) {
        char work[LINE_SIZE],a[256],b[256]; snprintf(work,sizeof work,"%s",lines[i]); char *s=trim(work);
        if (sscanf(s,"function %255s %127s",a,b)==2) { strcpy(scope,b); continue; }
        if (starts(s,"end function")) { snprintf(scope,sizeof scope,"main"); continue; }
        if (sscanf(s,"var %255s %255s",a,b)==2 || sscanf(s,"paramdecl %255s %255s",a,b)==2) { add_symbol(b,scope,a); continue; }
        for(char *q=s;*q;q++) if(*q=='"'){char lit[512];size_t n=0;lit[n++]=*q++;while(*q&&n+2<sizeof lit){lit[n++]=*q;if(*q++=='"'&&(n<2||lit[n-2]!='\\'))break;}lit[n]='\0';collect_literal(lit);if(!*q)break;q--;}
        char *eq=strchr(s,'=');
        if (eq) {
            *eq='\0'; char *lhs=trim(s), *rhs=trim(eq+1); char x[256],op[16],y[512];
            const char *type="num";
            if (parse_binary(rhs,x,sizeof x,op,sizeof op,y,sizeof y) && !strcmp(op,"+") && (!strcmp(operand_type(x,scope),"text") || !strcmp(operand_type(y,scope),"text"))) type="text";
            else if (is_literal(rhs)) type="text";
            add_symbol(lhs,scope,type);
        }
    }
}

static int slot(const char *name,const char *scope) { int i=find_symbol(name,scope); if(i<0) i=find_symbol(name,"main"); return i<0?0:symbols[i].offset; }
static void load_operand(FILE *o,const char *s,const char *scope) {
    if (!strcmp(s,"true")) { fprintf(o,"    mov rax, 1\n"); return; }
    if (!strcmp(s,"false")) { fprintf(o,"    xor eax, eax\n"); return; }
    char *end; long long v=strtoll(s,&end,10);
    if (*s && *end=='\0') fprintf(o,"    mov rax, %lld\n",v);
    else if (is_literal(s)) { int i=string_index(s); if(i>=0) fprintf(o,"    lea rax, [rip + %s]\n",strings[i].label); }
    else { int off=slot(s,scope); if (!off) { fprintf(stderr,"codegen: unknown value '%s' in %s\n",s,scope); failed=1; } else fprintf(o,"    mov rax, QWORD PTR [rbp-%d]\n",off); }
}
static int is_text_value(const char *s,const char *scope) { return !strcmp(operand_type(s,scope),"text"); }
static void store(FILE *o,const char *lhs,const char *scope) { int off=slot(lhs,scope); if(!off){fprintf(stderr,"codegen: unknown destination '%s' in %s\n",lhs,scope);failed=1;}else fprintf(o,"    mov QWORD PTR [rbp-%d], rax\n",off); }
static void emit_prologue(FILE *o,const char *name) {
    fprintf(o,".globl %s\n%s:\n    push rbp\n    mov rbp, rsp\n    sub rsp, %d\n",name,name,FRAME_SIZE);
    if (strcmp(name,"main")) {
        int arg=0, in_target=0;
        for(int i=0;i<line_count;i++) { char w[LINE_SIZE],fn[128],ret[32],ty[32],id[128]; snprintf(w,sizeof w,"%s",lines[i]); char *s=trim(w);
            if(sscanf(s,"function %31s %127s",ret,fn)==2) { in_target=!strcmp(fn,name); continue; }
            if(!in_target) continue;
            if(starts(s,"end function")) break;
            if(sscanf(s,"paramdecl %31s %127s",ty,id)==2) { const char *regs[]={"rcx","rdx","r8","r9"}; if(arg<4) fprintf(o,"    mov QWORD PTR [rbp-%d], %s\n",slot(id,name),regs[arg]); else {fprintf(stderr,"codegen: functions with more than four parameters are not supported yet\n");failed=1;} ++arg; }
        }
    }
}
static void emit_epilogue(FILE *o) { fprintf(o,"    add rsp, %d\n    pop rbp\n    ret\n",FRAME_SIZE); }

static void emit_assignment(FILE *o,char *lhs,char *rhs,const char *scope,char args[][512],int *arg_count) {
    char a[256],op[16],b[512];
    int n=parse_binary(rhs,a,sizeof a,op,sizeof op,b,sizeof b);
    if (!strncmp(rhs,"call ",5)) {
        char fn[128]; int argc=0; if(sscanf(rhs+5,"%127[^,], %d",fn,&argc)!=2){fprintf(stderr,"codegen: malformed call: %s\n",rhs);failed=1;return;}
        const char *regs[]={"rcx","rdx","r8","r9"}; if(argc>4||argc!=*arg_count){fprintf(stderr,"codegen: call supports up to four arguments and must match param instructions\n");failed=1;return;}
        for(int k=0;k<argc;k++){load_operand(o,args[k],scope);fprintf(o,"    mov %s, rax\n",regs[k]);}
        fprintf(o,"    call %s\n",fn); *arg_count=0; store(o,lhs,scope); return;
    }
    if(n && !strcmp(op,"+") && (is_text_value(a,scope)||is_text_value(b,scope))) {
        load_operand(o,a,scope); fprintf(o,"    mov rcx, rax\n"); load_operand(o,b,scope); fprintf(o,"    mov rdx, rax\n    call luma_concat\n"); store(o,lhs,scope); return;
    }
    if(n) {
        load_operand(o,a,scope); fprintf(o,"    mov r10, rax\n"); load_operand(o,b,scope); fprintf(o,"    mov rbx, rax\n    mov rax, r10\n");
        if(!strcmp(op,"+")) fprintf(o,"    add rax, rbx\n"); else if(!strcmp(op,"-")) fprintf(o,"    sub rax, rbx\n"); else if(!strcmp(op,"*")) fprintf(o,"    imul rax, rbx\n"); else if(!strcmp(op,"/")){fprintf(o,"    cqo\n    idiv rbx\n");} else if(!strcmp(op,"%")){fprintf(o,"    cqo\n    idiv rbx\n    mov rax, rdx\n");}
        else if(!strcmp(op,"==")||!strcmp(op,"!=")||!strcmp(op,"<")||!strcmp(op,"<=")||!strcmp(op,">")||!strcmp(op,">=")){const char *cc=!strcmp(op,"==")?"sete":!strcmp(op,"!=")?"setne":!strcmp(op,"<")?"setl":!strcmp(op,"<=")?"setle":!strcmp(op,">")?"setg":"setge";fprintf(o,"    cmp rax, rbx\n    %s al\n    movzx rax, al\n",cc);}
        else {fprintf(stderr,"codegen: unsupported operator '%s'\n",op);failed=1;return;}
        store(o,lhs,scope);return;
    }
    if(rhs[0]=='-'||rhs[0]=='!') {
        load_operand(o,rhs+1,scope);
        if(rhs[0]=='-') fprintf(o,"    neg rax\n");
        else fprintf(o,"    test rax, rax\n    sete al\n    movzx rax, al\n");
        store(o,lhs,scope); return;
    }
    if(is_literal(rhs)) { load_operand(o,rhs,scope); store(o,lhs,scope); return; }
    char *end; long long v=strtoll(rhs,&end,10); if(*rhs&&!*end){fprintf(o,"    mov rax, %lld\n",v);store(o,lhs,scope);return;}
    load_operand(o,rhs,scope);store(o,lhs,scope);
}

static int generate(const char *path) {
    FILE *o=fopen(path,"w"); if(!o){perror(path);return 1;}
    fprintf(o,".intel_syntax noprefix\n.section .rdata,\"dr\"\n");
    for(int i=0;i<string_count;i++) fprintf(o,"%s:\n    .asciz %s\n",strings[i].label,strings[i].text);
    fprintf(o,".text\n.extern luma_print_num\n.extern luma_print_text\n.extern luma_print_newline\n.extern luma_concat\n.extern luma_read_num\n");
    char scope[128]="main"; int in_function=0,main_started=0;
    char args[16][512]; int arg_count=0;
    for(int i=0;i<line_count;i++){
        char w[LINE_SIZE],a[256],b[512];snprintf(w,sizeof w,"%s",lines[i]);char *s=trim(w);if(!*s||*s=='#')continue;
        if(sscanf(s,"function %255s %127s",a,b)==2){strcpy(scope,b);emit_prologue(o,scope);in_function=1;continue;}
        if(starts(s,"end function")){if(in_function)emit_epilogue(o);strcpy(scope,"main");in_function=0;continue;}
        if(starts(s,"paramdecl ")||starts(s,"var "))continue;
        if(starts(s,"param ")){if(arg_count<16)snprintf(args[arg_count++],sizeof args[0],"%s",trim(s+6));else{fprintf(stderr,"codegen: too many call arguments\n");failed=1;}continue;}
        if(!in_function&&!main_started){emit_prologue(o,"main");main_started=1;}
        if(starts(s,"print")){char *value=trim(s+5);if(!*value)fprintf(o,"    call luma_print_newline\n");else{load_operand(o,value,scope);fprintf(o,"    mov rcx, rax\n    call %s\n",is_text_value(value,scope)?"luma_print_text":"luma_print_num");}continue;}
        if(starts(s,"read ")){char *dest=trim(s+5);int off=slot(dest,scope);if(!off){fprintf(stderr,"codegen: unknown input destination '%s'\n",dest);failed=1;}else fprintf(o,"    lea rcx, [rbp-%d]\n    call luma_read_num\n",off);continue;}
        if(starts(s,"goto ")){fprintf(o,"    jmp %s\n",trim(s+5));continue;}
        if(starts(s,"ifFalse ")){char cond[128],label[128];if(sscanf(s,"ifFalse %127s goto %127s",cond,label)==2){load_operand(o,cond,scope);fprintf(o,"    cmp rax, 0\n    je %s\n",label);}else failed=1;continue;}
        if(sscanf(s,"label %127s",a)==1){fprintf(o,"%s:\n",a);continue;}
        size_t len=strlen(s);if(len&&s[len-1]==':'){s[len-1]='\0';fprintf(o,"%s:\n",trim(s));continue;}
        if(starts(s,"return")){char *v=trim(s+6);if(*v)load_operand(o,v,scope);emit_epilogue(o);continue;}
        char *eq=strchr(s,'=');if(eq){*eq='\0';emit_assignment(o,trim(s),trim(eq+1),scope,args,&arg_count);continue;}
        fprintf(stderr,"codegen: unsupported IR: %s\n",s);failed=1;
    }
    if(!main_started){emit_prologue(o,"main");main_started=1;}
    fprintf(o,"    xor eax, eax\n"); emit_epilogue(o);fclose(o);return failed?1:0;
}

int main(int argc,char **argv){const char *input=argc>1?argv[1]:"optimized.ir",*output=argc>2?argv[2]:"program.s";FILE *f=fopen(input,"r");if(!f){perror(input);return 1;}char buf[LINE_SIZE];while(fgets(buf,sizeof buf,f)){if(line_count>=MAX_ITEMS){fprintf(stderr,"codegen: IR has too many lines\n");fclose(f);return 1;}snprintf(lines[line_count++],LINE_SIZE,"%s",buf);}fclose(f);pass_one();if(failed)return 1;if(generate(output))return 1;printf("Generated x86-64 Windows assembly: %s\n",output);return 0;}
