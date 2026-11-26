#include "physics.h"
#include "util.h"

//a ia array of inventory n is inventory count and x is character symbol
bool hasItem(const char a[],int n,int x)
{
for (int i=0;i<n;i++)
if (a[i]==x)
return true;
return false;
}

bool addItem(char a[],int& n,char x)
{
if(n<0||n>=MAX_INVENTORY_CAPACITY)
return false;
a[n++]=x;
return true;
}

bool removeItem(char a[],int& n,char x)
{
for(int i=0;i<n;i++)
if(a[i]==x)
{for(int j=i;j<n-1;j++)
a[j]= a[j+1];
n--;
return true;
}
return false;
}

