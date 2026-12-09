#include &lt;iostream&gt;
#include &lt;fstream&gt;
#include &lt;string&gt;
using namespace std;

void addEmployee()
{
string id, name, department, designation;

cout &lt;&lt; &quot;Enter employee ID: &quot;;
getline(cin, id);

cout &lt;&lt; &quot;Enter full name: &quot;;
getline(cin, name);

cout &lt;&lt; &quot;Enter department: &quot;;
getline(cin, department);

cout &lt;&lt; &quot;Enter designation: &quot;;
getline(cin, designation);

ofstream file(&quot;employee_details.txt&quot;, ios::app);

if (!file) {
cout &lt;&lt; &quot;Could not open the file for writing.\n&quot;;

return;
}

file &lt;&lt; id &lt;&lt; &quot; | &quot; &lt;&lt; name &lt;&lt; &quot; | &quot;
&lt;&lt; department &lt;&lt; &quot; | &quot; &lt;&lt; designation &lt;&lt; &#39;\n&#39;;
file.close();

if (file)
cout &lt;&lt; &quot;Employee record saved.\n&quot;;
else
cout &lt;&lt; &quot;Could not save the record.\n&quot;;
}

void displayEmployees()
{
ifstream file(&quot;employee_details.txt&quot;);

if (!file)
{
cout &lt;&lt; &quot;Could not open the employee file. Add a record first.\n&quot;;
return;
}

cout &lt;&lt; &quot;\nID | Name | Department | Designation\n&quot;;

string line;
while (getline(file, line))
{

cout &lt;&lt; line &lt;&lt; &#39;\n&#39;;
}

file.close();
}

int main()
{
string choice;

while (true)
{
cout &lt;&lt; &quot;\n1. Add employee\n&quot;
&lt;&lt; &quot;2. Display employees\n&quot;
&lt;&lt; &quot;3. Exit\n&quot;
&lt;&lt; &quot;Enter your choice: &quot;;

if (!getline(cin, choice) || choice == &quot;3&quot;)
break;

if (choice == &quot;1&quot;)
addEmployee();
else if (choice == &quot;2&quot;)
displayEmployees();
else
cout &lt;&lt; &quot;Please enter 1, 2, or 3.\n&quot;;
}

return 0;
}
