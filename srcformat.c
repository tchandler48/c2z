
 

   char abc[10];
   int x;
   int z;

int main(int argc, char *argv[])
{
 
   printf("ctest13 test atoi program\n");
 
   strcpy(abc, "1");
   x = atoi(abc);
   printf("x1 = %d\n",x); 
 
   strcpy(abc, "12");
   x = atoi(abc);
   printf("x2 = %d\n",x);

   strcpy(abc, "123");
   x = atoi(abc);
   printf("x3 = %d\n",x);

   strcpy(abc, "1234");
   x = atoi(abc);
   printf("x4 = %d\n",x);

   strcpy(abc, "12345");
   x = atoi(abc);
   printf("x5 = %d\n",x);



   printf("ctest13 end atoi program\n");
}
