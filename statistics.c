#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct
{char word[100];
 int count;
}wordcount;

void sort(wordcount *p[],int n)
{int i,j,max;
 wordcount *d;
 for(i=0;i<n-1;++i)
 {max=i;
  for(j=i+1;j<n;++j)
   if((p[max]->count<p[j]->count)||(p[max]->count==p[j]->count&&strcmp(p[max]->word,p[j]->word)>0))
    max = j;
  if(max!=i)
  {d=p[i];
   p[i]=p[max];
   p[max]=d;
  }
 }
}

int main(int argc,char *argv[])
{wordcount *y = NULL,**x;
 int wa=0;
 FILE *fp;
 int i,j,k;

 if((fp=fopen(argv[1],"r"))==NULL)
 {printf("can't open this file!\n");
  exit(1);
 }

 i=-1;
 while(wa!=EOF)
 {++i;
  y = (wordcount*)realloc(y, (i+1)*sizeof(wordcount));
  y[i].count=1;
  j=-1;
  while(((wa=fgetc(fp))>='a'&&wa<='z')||(wa>='A'&&wa<='Z')||(wa=='\''))
  {++j;
   y[i].word[j]=wa;
  }
  if(j==-1) --i;
  else
  {y[i].word[j+1]='\0';
   strlwr(y[i].word);
   for(k=0;k<=i-1;k++)
   {if(strcmp(y[k].word,y[i].word)==0)
    {y[k].count++;
	 --i;
	 break;
    }
   }
  }
 }
 fclose(fp);

 if(i==-1)
 {printf("there is no words in this file!\n");
  free(y);
  return 0;
 }
 
 else
 {x = (wordcount**)malloc((i+1)*sizeof(wordcount*));
  for(k=0;k<=i;++k)
   x[k]=&y[k];
  sort(x,i+1);
 }
 for(k=0;k<=i;++k)
  printf("%s  %d\n",x[k]->word,x[k]->count);
 free(x);
 free(y);
 return 0;
}