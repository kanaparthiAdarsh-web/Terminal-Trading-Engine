#include<stdio.h>
#include<conio.h>
#include<stdlib.h>
int next_OrderID=101;
struct Order
{
    int ID;
    char Stock_Ticker;
    int shares;
    struct Order *next;
};
struct Order *front=NULL;
struct Order *rear=NULL;
struct CancelStack
{
	int cancelledID;
	struct CancelStack *next;
};
struct CancelStack *cancelTop=NULL;
struct Asset
{
	char ticker;
	int total_shares;
	struct Asset *prev;
	struct Asset *next;
};
struct Asset *head=NULL;
void pushCancel(int id)
{
	struct CancelStack *temp;
	temp=(struct CancelStack*)malloc(sizeof(struct CancelStack));
	temp->cancelledID=id;
	temp->next=cancelTop;
	cancelTop=temp;
}
void enqueueOrder(int id,char tick,int shares)
{
	struct Order *temp;
	temp=(struct Order*)malloc(sizeof(struct Order));
	temp->ID=id;
	temp->Stock_Ticker=tick;
	temp->shares=shares;
	temp->next=NULL;
	if(front)
	{
		rear->next=temp;
		rear=temp;
	}
	else
		front=rear=temp;
}
int popCancel()
{
	struct CancelStack *temp;
	int id;
	if(cancelTop==NULL)
		return(-1);
	temp=cancelTop;
	id=temp->cancelledID;
	cancelTop=cancelTop->next;
	free(temp);
	return(id);
}
struct Order* dequeueOrder()
{
	struct Order *temp;
	if(front==NULL)
		return(NULL);
	temp=front;
	front=front->next;
	if(front==NULL)
		rear=NULL;
	return(temp);
}
void updateportfolio(char tick,int share)
{
	struct Asset *walk=head;
	struct Asset *temp;
	while(walk!=NULL)
	{
		if(walk->ticker==tick)
		{
			walk->total_shares+=share;
			return;
		}
		walk=walk->next;
	}
	temp=(struct Asset*)malloc(sizeof(struct Asset));
	temp->ticker=tick;
	temp->total_shares=share;
	temp->next=NULL;
	temp->prev=NULL;
	if(head==NULL)
		head=temp;
	else
	{
		temp->next=head;
		head->prev=temp;
		head=temp;
	}
}
void menu()
{
    clrscr();
    gotoxy(25,4);printf("=== AIML TRADING TERMINAL ===");
     gotoxy(25,6);printf("1. Place New Buy Order");
     gotoxy(25,7);printf("2. Cancel Last Order (Undo)");
     gotoxy(25,8);printf("3. Execute Pending Oders");
     gotoxy(25,9);printf("4. View Active Portfolio");
     gotoxy(25,10);printf("5. Exit");
     gotoxy(25,11);printf("Enter your choice: ");
}
void main()
{
    struct Asset *vault;
    struct Order *walk,*processingOrder;
    int choice,share,targetID,count=0,row=5;
    char tick[1];
    while(1)
    {
	menu();
	scanf("%d", &choice);
	clrscr();
	switch(choice)
	{
	    case 1:
		gotoxy(25,2);printf("=== PLACE NEW BUY ORDER ===\n");
		gotoxy(25,4);printf("Enter Stock Ticker: ");
		scanf("%s",&tick[0]);
		gotoxy(25,5);printf("Enter number of Shares: ");
		scanf("%d",&share);
		enqueueOrder(next_OrderID,tick[0],share);
		pushCancel(next_OrderID);
		clrscr();
		gotoxy(35,13);
		printf("Success order");
		gotoxy(25,14);
		printf("#%d placed for %d shares of '%c'!\n",next_OrderID,share,tick[0]);
		next_OrderID+=1;
		break;
	    case 2:
		targetID=popCancel();
		walk=front;
		gotoxy(25,2);printf("=== CANCEL LAST ORDER ===");
		if(targetID==-1)
		{
			clrscr();
			gotoxy(30,13);printf("ERROR No recent orders to cancel!");
			break;
		}
		else
		{
			while(walk)
			{
				if(walk->ID==targetID)
				{
					walk->shares=0;
					break;
				}
				walk=walk->next;
			}
		clrscr();
		gotoxy(35,13);printf("Success order");
		gotoxy(25,14);printf("#%d has been cancelled.",targetID);
		}
		break;
	    case 3:
		gotoxy(25,2);printf("=== EXECUTING TRADES ===");
		while(front!=NULL)
		{
			processingOrder=(struct Order*)dequeueOrder();
			if(processingOrder->shares==0)
			{
				printf("\nIgnoring Order #%d(Cancelled by user).",processingOrder->ID);
				free(processingOrder);
			}
			else
			{
				printf("\nEXECUTED Order #%d: Bought %d shares of '%c'",processingOrder->ID,processingOrder->shares,processingOrder->Stock_Ticker);
				updateportfolio(processingOrder->Stock_Ticker,processingOrder->shares);
				free(processingOrder);
				count++;
			}
		}
		if(count==0)
			printf("\nNo valid Order to execute!");
		else
			printf("\nSuccessfully executed %d Trades.",count);
		break;
	    case 4:
		vault=head;
		gotoxy(25,2);printf("=== ACTIVE PORTFOLIO ===");
		if(vault==NULL)
		{
			gotoxy(25,4);printf("Your portfolio is completely empty.");
		}
		else
		{
			while(vault!=NULL)
			{
				gotoxy(25,row);
				printf("Asset: '%c'| Total Shares: %d",vault->ticker,vault->total_shares);
				vault=vault->next;
				row++;
			}
		}
		break;

	    case 5:
		printf("\2Thankyou visit again\2");
		getch();
		exit(0);
	    default:
		printf("Invalid choice. Please try again.\n");
		break;
	}
	getch();
    }
}
