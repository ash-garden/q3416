/*
 ============================================================================
 Name        : test.c
 Author      : 
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <memory.h>

#define CONCAT_INNER( a, b )	a##b
#define CONCAT(a, b)	CONCAT_INNER(a,b)
#define UNIQUE_NAME		CONCAT(_UNIQ_, __LINE__  )
#define UNIQUE_NAME1		CONCAT(_UNIQ1_, __LINE__  )
#define UNIQUE_NAME2		CONCAT(_UNIQ2_, __LINE__  )

#define IF_ASN( type, expr, cmp_op, value)	\
	type UNIQUE_NAME = expr;	\
	if(	 UNIQUE_NAME cmp_op value )
#define IF_ASN_INT( expr, cmp_op, value)	\
	int UNIQUE_NAME = expr;	\
	if(	 UNIQUE_NAME cmp_op value )

#define IF_ASN2( type, expr, cmp_op, value, lgc_op12, type2, expr2, cmp_op2, value2)	\
	type	UNIQUE_NAME1  = expr;	\
	type2	UNIQUE_NAME2 = expr2;	\
	if(	 	(UNIQUE_NAME1 cmp_op value ) lgc_op12	\
			(UNIQUE_NAME2 cmp_op value ))
#define IF_ASN2_INT(  expr, cmp_op, value, lgc_op12, expr2, cmp_op2, value2)	\
	int		UNIQUE_NAME1  = expr;	\
	int		UNIQUE_NAME2 = expr2;	\
	if(	 	(UNIQUE_NAME1 cmp_op value ) lgc_op12	\
			(UNIQUE_NAME2 cmp_op value ))


int invalidArryLen(void)
{
	printf("error\n");
	return -1;
}

/* 配列数はintを上限とする */
#define COUNT_ARRAY(x)		 (sizeof(x)/sizeof(x[0])<=INT_MAX)? (int)(sizeof(x)/sizeof(x[0])):invalidArryLen()

typedef struct
{
	unsigned char a;
	unsigned char b;
}T_XXX;

unsigned char yyy[(unsigned int)100 ];

int main(void) {

	const char*	temp1 = "aaaa";
	const char*	temp3 = "aaaa";
	const char*	temp4 = "aaaa";
/*	unsigned char* zzz = (unsigned char*)malloc((unsigned int)INT_MAX+1);*/


	T_XXX xxx[] = {
			{0,0},
			{1,1}
	};
	if( strcmp(temp1, temp3) == 0)
	{
		printf("same string!!\n");
	}

	IF_ASN(int, strcmp(temp1,temp3),==,0)
	{
		printf("same string!!\n");
	}

	IF_ASN2(int, strcmp(temp1,temp3), ==, 0, &&,
			int, strcmp(temp1,temp4), ==, 0)
	{
		printf("same string!!\n");
	}


/*	int z = (sizeof(xxx)/sizeof(xxx[0])<=INT_MAX)? sizeof(xxx)/sizeof(xxx[0]):0;printf("error") ;*/
	int x = COUNT_ARRAY(xxx);
	int y = COUNT_ARRAY(yyy);
/*	int z = COUNT_ARRAY(zzz); */

	printf("!!!Hello World!!!%d,%d\n",x,y); /* prints !!!Hello World!!! */
	return EXIT_SUCCESS;
}
