
#define BUFSIZE             78
#define LINE_NUM            6
#define TOKEN_LEN           21
#define VAR_NAME            32
#define LLEN                33
#define TOKEN_LEN           21
#define MAX_VARS           100

	FILE *pgm, *f_out,*f_in;
	char *prog_name;
	char p_string[BUFSIZE];
       char array1[25][50];
       char array2[25][10];
	char t_holder[20];
	char s_holder[BUFSIZE];
       char token[TOKEN_LEN];
       char xstring[BUFSIZE];
	 int nrows;
 	 int ncolumns=BUFSIZE;
	 int line_ndx;
	 int s_pos, e_pos;

        int iv_stack[25];
       char in_stack[25][50];
	 int imax_vars = 0;

       void pgm_parser(void);
       void get_token(void);
       void parser(void);
       void xstring_array(void);
       void go_to(void);

/*	error.c 	*/
	void a_bort(int,int);

/*	input.c	*/
	void line_cnt(char *argv[]);
	void program_array(void);
	

/*	output.c	*/
	void beep(void);
	void cls(void);
	void get_prnstring(void);
	void get_prnvar(void);


/* 	utility.c	*/
	 int get_upper(int,int);
	 int get_alpha(int,int);
	 int get_digit(int,int);
	 int iswhite(int);
	

/*	variable.c 	*/
	void parse_let(void);
        int get_varvalue(void);
       void init_int(void);
       void clr_int(void);


#include "error.c"
#include "utility.c"
#include "output.c"
#include "variable.c"
#include "input.c"


int main(int argc, char *argv[])
{	
  int I;

  printf("BXBasic Intepreter\n");
  line_cnt(argv);
  program_array();
  pgm_parser();
  for(I=0; I < 6; I++);
  {
    printf("in_stack = %s\n",in_stack[I]);
  }

  for(I=0; I < 6; I++)
  {
    printf("iv_stack = %d\n",iv_stack[I]);
  }

  exit(1);
}


void pgm_parser()
{
  line_ndx = 0;
  while(line_ndx < nrows)
  {
    s_pos = 0;
    e_pos = 0;
    get_token();

    parser();
    line_ndx++;
  }
}
 

void get_token()
{
  char ch;
  int pi=0;
  int ti=0;
  int ab_code=3;
  int stlen;
  int x=line_ndx;

printf("get_token START\n");

  strcpy(p_string, array1[line_ndx]);
  stlen = strlen(p_string);  
  ch = p_string[pi];
  while((!isupper(ch)) && (pi < stlen))
  {
    pi++;
    ch = p_string[pi];
  }

  if(pi == stlen)
  {
    printf("get_token abort\n");
    a_bort(ab_code, x);
  }

  while(isupper(ch))
  {
    token[ti] = ch;
    ti++;
    pi++;
    ch = p_string[pi];
  }
  token[ti] = '\0';
printf("get_token token = %s\n",token);
  e_pos = pi;
}


void parser()
{
  int ab_code=4;
  int x=line_ndx;
  int process;

  process = 0;
  if(strcmp(token, "REM") == 0)
  {
    process = 1;
  }

  if(strcmp(token, "LET") == 0)
  {
    parse_let();
    process = 1;
  }

  if(strcmp(token, "PRINT") == 0)
  {
    xstring_array();
    get_prnstring();
    process = 1;
  }

  if(strcmp(token, "GOTO") == 0)
  {
    go_to();
    process = 1;
  }

  if(strcmp(token, "BEEP") == 0)
  {
    process = 1;
  }

  if(strcmp(token, "CLS") == 0)
  {
    process = 1;
  }

  if(strcmp(token, "END") == 0)
  {
    process = 1;
    printf("End of Program\n");
    line_ndx = nrows;
  }

  if(process == 0)
  {
    a_bort(ab_code, x);
  }
}

void xstring_array()
{
  char ch;
  int pi;
  int si=0;
  int ab_code;
  int stlen;
  int  x=line_ndx;

  pi = e_pos;
  pi = iswhite(pi);
  e_pos = pi;
  ch = p_string[pi];
  if(ch == ':')
  {
    return;
  }
  if(isalpha(ch))
  {
    return;
  }
  stlen = strlen(p_string);
  if((ch != '\"') || (pi == stlen))
  {
    ab_code=9;
    a_bort(ab_code, x);
  }
  else
  {
    ch = ' ';
    while((ch != '\"') && (pi < stlen))
    {
      si++;
      pi++;
      ch = p_string[pi];
    }
    if((si <= 1) && (pi < stlen))
    {
      ab_code=5;
      a_bort(ab_code, x);
    }
    else
    {
      if(pi >= stlen)
      {
        ab_code=6;
        a_bort(ab_code, x);
      }
      else
      {
        si++;
      }
    }
  }
}



void go_to()
{
  char ch;
  char gtl_holder[5];
   int pi;
   int lh = 0;
   int ab_code=8;
   int xtest;
   int stlen;
   int x=line_ndx;
   int I;
   int ret;
   int x3;

printf("goto p_string = %s\n",p_string);
  ch = ' ';
  gtl_holder[0] = '\0';
  ch = p_string[pi];
  while(ch != ' ')
  {
    ch = p_string[pi];
    pi++;
  }

  while(ch == ' ')
  {
    ch = p_string[pi];
    pi++;
  }

  while(ch != ' ')
  {
    ch = p_string[pi];
    pi++;
  }

  while(ch == ' ')
  {
    ch = p_string[pi];
    pi++;
  }

printf("goto #0 ch = %s\n",ch);
  lh = 0;
  while(isdigit(ch))
  {
    gtl_holder[lh] = ch;
   
    lh++;
 
    ch = p_string[pi];
printf("goto #0a ch = %s\n",ch);
    pi++;
  }
  gtl_holder[lh] = '\0';

  pi = 0;
  xtest = 99;
  while(pi < nrows)
  {
    printf("goto #1 gtl_holder = %s\n",gtl_holder);
    printf("goto #2 array2 = %s\n",array2[pi]);
    xtest = strcmp(array2[pi], gtl_holder);

    if(xtest == 0)
    {
       goto end_test;
    }


  }

end_test:

  pi--;
  line_ndx = pi;
}

