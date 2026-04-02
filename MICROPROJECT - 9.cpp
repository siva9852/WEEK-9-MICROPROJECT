#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct node{
    int id, height;
    char name[30], dept[30];
    float cgpa;
    struct node *left, *right;
};

/* ---------- Utility ---------- */
int height(struct node *n){
    return (n==NULL)?0:n->height;
}

int max(int a,int b){
    return (a>b)?a:b;
}

struct node* create(int id,char name[],char dept[],float cgpa){
    struct node* n=(struct node*)malloc(sizeof(struct node));
    n->id=id;
    strcpy(n->name,name);
    strcpy(n->dept,dept);
    n->cgpa=cgpa;
    n->height=1;
    n->left=n->right=NULL;
    return n;
}

int balance(struct node *n){
    return (n==NULL)?0:height(n->left)-height(n->right);
}

/* ---------- Rotations ---------- */
struct node* rightRotate(struct node *y){
    struct node *x=y->left;
    struct node *t2=x->right;

    x->right=y;
    y->left=t2;

    y->height=max(height(y->left),height(y->right))+1;
    x->height=max(height(x->left),height(x->right))+1;

    return x;
}

struct node* leftRotate(struct node *x){
    struct node *y=x->right;
    struct node *t2=y->left;

    y->left=x;
    x->right=t2;

    x->height=max(height(x->left),height(x->right))+1;
    y->height=max(height(y->left),height(y->right))+1;

    return y;
}

/* ---------- Insert ---------- */
struct node* insert(struct node* root,int id,char name[],char dept[],float cgpa){

    if(root==NULL)
        return create(id,name,dept,cgpa);

    if(id < root->id)
        root->left = insert(root->left,id,name,dept,cgpa);
    else if(id > root->id)
        root->right = insert(root->right,id,name,dept,cgpa);
    else return root;

    root->height = 1 + max(height(root->left),height(root->right));

    int b = balance(root);

    if(b>1 && id < root->left->id) return rightRotate(root);
    if(b<-1 && id > root->right->id) return leftRotate(root);

    if(b>1 && id > root->left->id){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(b<-1 && id < root->right->id){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

/* ---------- Find Min ---------- */
struct node* minNode(struct node* root){
    while(root->left != NULL)
        root = root->left;
    return root;
}

/* ---------- Delete ---------- */
struct node* deleteNode(struct node* root,int id){

    if(root==NULL) return root;

    if(id < root->id)
        root->left = deleteNode(root->left,id);
    else if(id > root->id)
        root->right = deleteNode(root->right,id);
    else{
        if(root->left==NULL || root->right==NULL){
            struct node* temp = root->left ? root->left : root->right;

            if(temp==NULL){
                free(root);
                return NULL;
            }else{
                *root = *temp;
                free(temp);
            }
        }else{
            struct node* temp = minNode(root->right);

            root->id = temp->id;
            strcpy(root->name,temp->name);
            strcpy(root->dept,temp->dept);
            root->cgpa = temp->cgpa;

            root->right = deleteNode(root->right,temp->id);
        }
    }

    root->height = 1 + max(height(root->left),height(root->right));

    int b = balance(root);

    if(b>1 && balance(root->left)>=0) return rightRotate(root);
    if(b>1 && balance(root->left)<0){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(b<-1 && balance(root->right)<=0) return leftRotate(root);
    if(b<-1 && balance(root->right)>0){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

/* ---------- Search ---------- */
struct node* search(struct node* root,int id,int *comp){
    if(root==NULL) return NULL;

    (*comp)++;

    if(id==root->id) return root;

    if(id < root->id)
        return search(root->left,id,comp);
    else
        return search(root->right,id,comp);
}

/* ---------- Traversals ---------- */
void inorder(struct node* root){
    if(root){
        inorder(root->left);
        printf("%d %s %s %.2f\n",root->id,root->name,root->dept,root->cgpa);
        inorder(root->right);
    }
}

void preorder(struct node* root){
    if(root){
        printf("%d ",root->id);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct node* root){
    if(root){
        postorder(root->left);
        postorder(root->right);
        printf("%d ",root->id);
    }
}

/* ---------- Range ---------- */
void range(struct node* root,int L,int R){
    if(root==NULL) return;

    if(root->id > L)
        range(root->left,L,R);

    if(root->id >= L && root->id <= R)
        printf("%d %s\n",root->id,root->name);

    if(root->id < R)
        range(root->right,L,R);
}

/* ---------- Main ---------- */
int main(){

    struct node* root=NULL;
    int ch,id,L,R,comp;
    char name[30],dept[30];
    float cgpa;

    while(1){
        printf("\n1.Insert 2.Search 3.Delete 4.Inorder 5.Preorder 6.Postorder 7.Range 8.Exit\n");
        scanf("%d",&ch);

        switch(ch){

            case 1:
                printf("Enter id name dept cgpa: ");
                scanf("%d %s %s %f",&id,name,dept,&cgpa);
                root = insert(root,id,name,dept,cgpa);
                break;

            case 2:
                comp=0;
                printf("Enter id: ");
                scanf("%d",&id);
                {
                    struct node* s = search(root,id,&comp);
                    if(s)
                        printf("Found: %s %s %.2f Comparisons:%d\n",s->name,s->dept,s->cgpa,comp);
                    else
                        printf("Not Found\n");
                }
                break;

            case 3:
                printf("Enter id: ");
                scanf("%d",&id);
                root = deleteNode(root,id);
                break;

            case 4: inorder(root); break;
            case 5: preorder(root); break;
            case 6: postorder(root); break;

            case 7:
                printf("Enter range: ");
                scanf("%d %d",&L,&R);
                range(root,L,R);
                break;

            case 8: exit(0);
        }
    }
}
