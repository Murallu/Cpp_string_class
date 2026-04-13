#include<iostream>
#include<string.h>
#include<stdlib.h>
using namespace std;
class string_class
{
    char *p;
    int len;
    public:
    string_class()
    {
        cout << "Default Constructor" << endl;
        p = NULL;
        len = 0;
    }
    string_class(const char *s)
    {
        cout << "Parametrized Constructor" << endl;
	
	for(len = 0; s[len]; len++);
	p = new char[len + 1];
	for(int i = 0; i<=len; i++)
	p[i] = s[i];
       // p = new char[strlen(s) + 1];
       // strcpy(p,s);
    }
    string_class( const string_class &t)
    {
        cout << "Copy Constructor" << endl;
	/*p = new char[t.len+1];
	for(int i =0;i<=t.len;i++)
	p[i] = t.p[i];
        p = new char[strlen(t.p) + 1];
        strcpy(p,t.p);*/
	len = t.len;
	p = new char[len + 1];
	//my_strcpy((string_class&)t, *this);
	for(int i =0; i<=len;i++)
	p[i] = t.p[i];
    }
    ~string_class()
    {
        cout << "Destructor Called" << endl;
        delete []  p;
        
    }
    //Friend Functions
    friend void my_strcpy(string_class &,string_class &);
    friend void my_strncpy(string_class &, string_class &, int );
    friend void my_strcat(string_class &, string_class &);
    friend void my_strncat(string_class &, string_class &, int);
    friend int my_strcmp(string_class &, string_class &);
    friend int my_strncmp(string_class &, string_class &, int);
    friend void my_strrev(string_class &);
    friend void my_strupper(string_class &);
    friend void my_strlower(string_class &);
    friend char * my_strchr(string_class &, char);
    friend char * my_strrchr(string_class &, char);
    friend char *my_strstr(string_class &, string_class &);
    friend int my_strlen(string_class &);
    friend istream & operator >> (istream &, string_class &);
    friend ostream & operator << (ostream &, string_class &);

    //opeartor overloading
    string_class operator = (string_class s1)
    {
	delete [] p;
	len = s1.len;
	p = new char[len + 1];
	for(int i=0; i<=len;i++)
	p[i] = s1.p[i]; 
        //p = s1.p;
	//my_strcpy(s1, *this);
        return *this;
    }
    string_class operator + (string_class &c1)
    {
        string_class result;
        int len1 = strlen(p);
        int len2 = strlen(c1.p);
        result.len = len1 + len2;
        result.p = new char[len1 + len2 + 1];
        int i,j;
        for(i=0;p[i];i++)
        result.p[i] = p[i];

        for(j=0;c1.p[j];j++,i++)
        result.p[i] = c1.p[j];

        result.p[i] = '\0';

        return result;
    }

    bool operator == (string_class c1)
    {
        int i;
        for(i=0;p[i] && c1.p[i];i++)
        {
            if(p[i] != c1.p[i])
            break;
        }
        if(p[i] == c1.p[i])
        return true;
        else
        return false;
    }
    char operator [] (int index)
    {
        return p[index];
    }

    bool operator > (string_class &c1)
    {
        //return (my_strcmp(*this, c1) > 0);
	int i;
	for(i=0;p[i] && c1.p[i];i++)
	{
        if(p[i] > c1.p[i])
        return true;

		if(p[i] < c1.p[i])
		return false;
	}
	if(p[i] > c1.p[i])
	return true;

    return false;
    }

    bool operator < (string_class &c1)
    {
        //return (my_strcmp(*this, c1) < 0);
	int i;
	for(i=0;p[i] && c1.p[i];i++)
	{
        if(p[i] < c1.p[i])
        return true;

		if(p[i] > c1.p[i])
		return false;
	}
	if(p[i] < c1.p[i])
	return true;
    return false;
	
    }

    bool operator >= (string_class &c1)
    {
        //return (my_strcmp(*this, c1) >= 0);
	int i;
	for(i=0;p[i] && c1.p[i];i++)
	{
		if(p[i] > c1.p[i])
		return true;

        if(p[i] < c1.p[i])
        return false;
	}
	if(p[i] >= c1.p[i])
	return true;
    return false;
    }
    bool operator <= (string_class &c1)
    {
        //return (my_strcmp(*this, c1) <= 0);
	int i;
	for(i=0;p[i] && c1.p[i];i++)
	{
		if(p[i] < c1.p[i])
		return true;

        if(p[i] > c1.p[i])
        return false;
	}
	if(p[i] <= c1.p[i])
	return true;
    return false;
    }
    
};
istream & operator >> (istream &in, string_class &c1)
{
char temp[1000];
//in.ignore();
in>>ws;
in.getline(temp, 1000);
delete [] c1.p;
//c1.len = strlen(temp);
for(c1.len = 0; temp[c1.len]; c1.len++);
c1.p = new char[c1.len + 1];
//strcpy(c1.p, temp);
for(int i = 0; i<=c1.len; i++ )
c1.p[i] = temp[i]; 
return in;
    
}
ostream & operator << (ostream &out, string_class &c1)
{
    out << c1.p;
    return out;
}
int my_strlen(string_class &c1)
{
    int len;
    for(len=0; c1.p[len]; len++);
    return len;
}
void my_strcpy(string_class &src, string_class &dest)
{
    delete [] dest.p;
    dest.len = my_strlen(src);
    dest.p = new char[dest.len+1];
    for(int i =0;i<=dest.len;i++)
    dest.p[i] = src.p[i];
    cout << "The stirng after copying: " << dest.p << endl;

}
void my_strncpy(string_class &src, string_class &dest, int n)
{
   delete [] dest.p;
    dest.len = my_strlen(src);
    dest.p = new char[dest.len+1];
    for(int i = 0; i<n && src.p[i] ; i++)
    dest.p[i] = src.p[i]; 
    cout << "The stirng after copying: " << dest.p << endl;
}
void my_strcat(string_class &src, string_class &dest)
{
     //delete [] dest.p;
    dest.len = my_strlen(dest);
    src.len = my_strlen(src);
    char *old = dest.p;
   char *temp = new char[src.len+dest.len+1];
   
    //dest.p = new char[dest.len + src.len + 1];
    int i,j;

    for(i=0;old[i];i++)
    temp[i] = old[i];
    for(j=0;src.p[j];j++,i++)
    temp[i] = src.p[j];
    temp[i] = '\0';
    delete [] old;
    dest.p = temp;
    //dest.len = my_strlen(dest);
    cout << "After concatenation: " << dest.p << endl;
}
void my_strncat(string_class &src, string_class &dest, int n)
{
    dest.len = my_strlen(dest);
    src.len = my_strlen(src);
    char *old = dest.p, *temp;
    temp = new char[src.len + dest.len + 1];
    int i,j;
    for(i=0;old[i];i++)
    temp[i] = old[i];

    for(j=0;src.p[j] && j<n;j++,i++)
    temp[i] = src.p[j];
    temp[i] = '\0';
    delete [] old;
    dest.p = temp;

    cout << "After concatenation: " << dest.p << endl;
}

// int my_strcmp(string_class &s1, string_class &s2)
// {
//     int i;
//     for(i=0;s1.p[i] && s2.p[i]; i++)
//     {
//         if(s1.p[i] != s2.p[i])
//         return s1.p[i] - s2.p[i];
//         break;
//     }
//     if(s1.p[i] == s2.p[i])
//     return 0;
//     // else
//     // return 0;
    
    
// }
int my_strcmp(string_class &s1, string_class &s2)
{
    int i;
    for(i=0; s1.p[i] && s2.p[i]; i++)
    {
        if(s1.p[i] != s2.p[i])
            return s1.p[i] - s2.p[i];
    }

    return s1.p[i] - s2.p[i];
}

int my_strncmp(string_class &s1, string_class &s2, int n)
{
    int i;
    for(i=0;s1.p[i] && s2.p[i] && i<n; i++)
    {
        if(s1.p[i] != s2.p[i])
        
        break;
    }
    if(s1.p[i] == s2.p[i])
    return 1;
    else
    return 0;
    
}

char *my_strchr(string_class &s1, char ch)
{
    int i;
    char *q = s1.p;
    for(i = 0; q[i]; i++)
    {
        if(q[i] == ch)
        return q+i;
    }
    return 0;

}
char * my_strrchr(string_class &s1, char ch)
{
    int len = my_strlen(s1);
    char *q = s1.p;
    int i;
    for(i = len-1; i>=0; i--)
    {
        if(q[i] == ch)
        return q+i;
    }
    return 0;
}

void my_strrev(string_class &s1)
{
    char *q = s1.p;
    char *p = s1.p;
    char temp;
    while(*q)
    q++;
    q--;
    while(p < q)
    {
        temp = *p;
        *p = *q;
        *q = temp;
        p++;
        q--;

    }
    //cout << "The modified string is: " << s1.p << endl;
}
void my_strupper(string_class &s1)
{
    int i;
    for(i=0;s1.p[i];i++)
    {
        if(s1.p[i] >= 'a' && s1.p[i] <= 'z')
        s1.p[i] = s1.p[i] - 32;
    }
}

void my_strlower(string_class &s1)
{
    int i;
    for(i=0;s1.p[i];i++)
    {
        if(s1.p[i] >= 'A' && s1.p[i] <= 'Z')
        s1.p[i] = s1.p[i] + 32;
    }
}
char *my_strstr(string_class &s1, string_class &s2)
{
    char *m_s = s1.p;
    char *s_s = s2.p;
    while(*m_s)
    {
        char *r = m_s;
        char *s = s_s;
        while(*r && *s && *r == *s)
        {
            r++;
            s++;
        }
        if(*s == '\0')
            return m_s;

        m_s++;
    }
}
int main()
{
    string_class s1, s2;
/*cout << "Enter two strings: " << endl;
cin >> s1;
cin.ignore();
cin >> s2;*/
    //my_strcpy(s1, s2);
    //my_strncpy(s1, s2, 3);
    //string_class s3("India");
    //my_strcat(s1, s2);
    //my_strncat(s1, s2, 3);
/*int result = my_strcmp(s1, s2);
  if(result == 0)
    cout << "Strings are equal" << endl;
   else
   cout << "Strings are not equal" << endl;*/
    //int result = my_strncmp(s1, s2, 3);
    // char *p = my_strrchr(s1, 'o');
    // if(p==0)
    // cout << "Character is not present" << endl;
    // else
    // cout << "Character is present" << endl;

    
    // if(result == 1)
    // cout << "Strings are equal and" << endl;
    // else
    // cout << "Strings are not equal &" << endl;
    //my_strrev(s1);
    //my_strupper(s1);
    //my_strlower(s2);
   // cout << "The reversed string is: "<< s2 << endl;
//    char *p;
//    if(p = my_strstr(s1, s2))
//     cout << "Substring is present"<< endl;
//     else
//         cout << "Not present" << endl;
	// string_class s3 = s1 + s2;
    // cout << "The concatenated string is: " << s3 << endl;
/*    if(s1 == s2)
    cout << "Strings are equal" << endl;
    else
    cout << "Strings are not equal" << endl;*/
     /*if(s1 > s2)
     cout << "String 1 is greater" << endl;
     else
     cout << "String 2 is greater" << endl;*/
/*	if(s1 == s2)
		cout << "Equal" << endl;
	else
		cout << "Not equal" << endl;*/
    //cout << s1[3] << endl;



    //-----------------------------switch case---------------------------------------------------------//
    int op;
    while(1)
    {
        cout << "Enter your choice of string operation: " << endl;
        cout << "1. String copy" << endl << "2. String compare" << endl << "3. String concatenate" << endl << "4. Search character" << endl << "5. Search substring"<< endl << "6. String length " << endl << "7. String upper" << endl << "8. String lower" << endl << "9. String reverse"<< endl <<"10. exit" << endl;
        cout << "Enter your choice: " << endl;
        cin >> op;
        switch(op)
        {
            // string copy
            case 1: int op1;
                    cout << "Enter the choice of string copy operation" << endl;
                    cout << "1. Using my_strcpy funcion" << endl << "2. Using my_strncpy funcion upto n" << endl << "3. Using = operator" << endl;
                    cout << "Enter your choice: " << endl;
                    cin >> op1;
                    switch(op1)
                    {
                        // using my_strcpy()
                        case 1: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                //string s2;
                                my_strcpy(s1, s2);
                                cout << "After coping the 2nd string is: " << s2 << endl;
                                break;}
                         // using my_strncpy()
                         case 2: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                               // string s2;
                                int n;
                                cout << "Enter the number you want to compare: " << endl;
                                cin >> n;
                                my_strncpy(s1, s2, n);
                                cout << "After coping the 2nd string is: " << s2 << endl; 
                                break;}
                        // using = operator
                        case 3: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                //string s2;
                                s2 = s1;
                                cout << "After coping the 2nd string is: " << s2 << endl; 
                                break; }   
                    }break;
                    // string comapre
            case 2: int op2;
                    cout << "Enter the choice of string compare operation" << endl;
                    cout << "1. Using my_strcmp funcion" << endl << "2. Using my_strncmp funcion upto n" << endl << "3. Using == operator" << endl << "4. Using >= operator" << endl << "5. Using <= operator" << endl << "6. Using > operator" << endl << "7. Uisng < operator";
                    cout << "Enter your choice: " << endl;
                    cin >> op2;
                    switch(op2)
                    {
                        //using my_strcmp
                        case 1: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                //cin.ignore();
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                int r = my_strcmp(s1, s2);
                                if(r == 0)
                                cout << "Strings are equal." << endl; 
                                else
                                cout << "Strings are not equal." << endl;
                                break;}
                        // using my_strncmp
                        case 2: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                int n;
                                cout << "Enter the number you wnat to compare the strings: " << endl;
                                cin >> n;
                                int r1 = my_strncmp(s1, s2, n);
                                if(r1 == 1)
                                cout << "Strings are equal." << endl; 
                                else
                                cout << "Strings are not equal." << endl;
                                break;}
                        // using == operator
                        case 3: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                if(s1 == s2)
                                cout << "Strings are equal." << endl; 
                                else
                                cout << "Strings are not equal." << endl;
                                break;}
                        // using >= operator
                        case 4: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                if(s1 >= s2)
                                cout << "String 1 is greater than or equal to string 2." << endl; 
                                else
                                cout << "String 1 is less than or equal to string 2." << endl;
                                break;}
                        // using <= operator
                        case 5: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                if(s1 <= s2)
                                cout << "String 1 is less than or equal to string 2." << endl; 
                                else
                                cout << "String 1 is greater than or equal to string 2." << endl;
                                break;}
                        // using > operator
                        case 6: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                if(s1 > s2)
                                cout << "String 1 is greater than string 2." << endl; 
                                else
                                cout << "String 1 is less than string 2." << endl;
                                break;}
                        // using < operator
                        case 7: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                if(s1 < s2)
                                cout << "String 1 is less than string 2." << endl; 
                                else
                                cout << "String 1 is greater to string 2." << endl;
                                break;}
                        
                    }break;
            // string concatenation
            case 3: int op3;
                    cout << "Enter the choice of string concatenate operation" << endl;
                    cout << "1. Using my_strcat funcion" << endl << "2. Using my_strncat funcion upto n" << endl << "3. Using + operator" << endl;
                    cout << "Enter your choice: " << endl;
                    cin >> op3;
                    switch(op3)
                    {
                        // using my_strcat
                        case 1: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                my_strcat(s1, s2);
                                cout << "The string after concatenation: " << s2 << endl;
                                break;}
                        // using my_strncat
                        case 2: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                int n;
                                cout << "Enter the number of characters to be concatenated: " << endl;
                                cin >> n;
                                my_strncat(s1, s2, n);
                                cout << "The string after concatenation: " << s2 << endl;
                                break;}
                        //using + operator
                        case 3: {cout << "Enter the 1st string: " << endl;
                                cin >> s1;
                                cout << "Enter the 2nd string: " << endl;
                                cin >> s2;
                                string_class s3;
                                s3 = s1 + s2;
                                cout << "The string after concatenation: " << s3 << endl;
                                break;}
                    }break;
            //search character
            case 4: int op4;
                    cout << "Enter the choice of string concatenate operation" << endl;
                    cout << "1. Using my_strchr funcion" << endl << "2. Using my_strrchr funcion" << endl;
                    cout << "Enter your choice: " << endl;
                    cin >> op4;
                    switch(op4)
                    {
                        // using my_strchr
                        case 1: {cout << "Enter the string: " << endl;
                                cin >> s1;
                                char ch;
                                cout << "Enter the character to be searched: " << endl;
                                cin >> ch;
                               char *p;
                              
                               if( p =  my_strchr(s1, ch))
                               cout << "Character found." << endl;
                               else
                               cout << "Character not found." << endl;
                                break;}
                        // using my_strrchr
                        case 2: {cout << "Enter the string: " << endl;
                                cin >> s1;
                                char ch1;
                                cout << "Enter the character to be searched: " << endl;
                                cin >> ch1;
                               char *t;
                               
                               if(t =  my_strrchr(s1, ch1))
                               cout << "Character found." << endl;
                               else
                               cout << "Character not found." << endl;
                                break;}
                        
                    }break;
            // search substring
            case 5: {cout << "Enter the main string: " << endl;
                    cin >> s1;
                    
                    cout << "Enter the substring: " << endl;
                    cin >> s2;
                    char *q;
                    if(q = my_strstr(s1, s2))
                    cout << "Substring found." << endl;
                    else
                    cout << "Substring not found." << endl;}
                    break;
            // string length
            case 6: {
                   cout << "Enter a string: " << endl;
                    cin >> s1;
                    int len = my_strlen(s1);
                    cout << "The length of the string is: " << len << endl;
                    }   break;
            //exit
            case 7: {
                        cout << "Enter the string: " << endl;
                        cin >> s1;
                        my_strupper(s1);
                        cout << "The string converted to uppercase: "<< s1 <<endl;
                        

                    }break;
            //string lower
            case 8: {
                        cout << "Enter the string: " << endl;
                        cin >> s1;
                        my_strlower(s1);
                        cout << "The string converted to lowercase: "<< s1 <<endl;
                    }break;
            // string reverse
            case 9: {
                        cout << "Enter the string: " << endl;
                        cin >> s1;
                        my_strrev(s1);
                        cout << "The string after reversing : "<< s1 <<endl;
                    }break;
            // exit
            case 10: exit(0);

        }
    }
}


