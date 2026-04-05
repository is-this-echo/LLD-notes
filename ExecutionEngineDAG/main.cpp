/* Debjyoti Ghosh*/
#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma")
#pragma GCC optimize("unroll-loops")
#include<bits/stdc++.h>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL)
#define ll long long
#define INF 2e18
#define PI 3.1415926535897932384626
#define mod 998244353
#define f first
#define s second 

double eps = 1e-12;

ll gcd(ll a, ll b) {if (b > a) {return gcd(b, a);} if (b == 0) {return a;} return gcd(b, a % b);}
void google(int t) {cout << "Case #" << t << ": ";}


/*
Design Apache airflow type workflow execution engine.
----------------------------------------------------
Design and implement a dynamic workflow execution engine that supports the definition and concurrent execution of tasks with dependencies. A workflow is modeled as a Directed Acyclic Graph (DAG) where each node represents a task. The engine must determine the correct execution order based on dependencies and execute independent tasks concurrently. It should also handle retries for tasks that fail and provide detailed execution logs.

API/Operations
--------------
submitWorkflow(workflow: Workflow): WorkflowExecutionResult Submit a complete workflow for execution. The result should include overall status and a mapping of task IDs to their execution status.

getTaskStatus(taskId: string): TaskStatus Retrieve the current status (e.g., pending, running, success, failed) of the specified task.

cancelWorkflow(workflowId: string): void Optionally support cancellation of an in-progress workflow.

Constraints
-----------
Concurrency: Use language-specific concurrency primitives to enable parallel execution of independent tasks.
Failure Handling: If a task exhausts its retry attempts and still fails, all tasks dependent on it should be skipped or marked as failed.
Logging: Execution logs should be comprehensive enough to trace the order and outcome of each task.
Bonus : Write some UTs

*/


int main()
{
    fastio();

    return 0;
}

