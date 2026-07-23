#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct Book
{
	int bookId;
	char bookName[50];
	char authorName[50];
	char category[30];
	float price;
	float rating;
}Book;

int size=10;

// Display All Books
void displayBooks(Book* barr,int size)
{
	printf("\nBookId  Book Name  Author  Category  Price  Rating\n");
	for(int i=0;i<size;i++)
	{
		printf("%d\t",barr[i].bookId);
		printf("%s\t",barr[i].bookName);
		printf("%s\t",barr[i].authorName);
		printf("%s\t",barr[i].category);
		printf("%.2f\t",barr[i].price);
		printf("%.1f\n",barr[i].rating);
	}
}

// Search By Book ID
int searchByBookId(Book* barr,int size,int id)
{
	for(int i=0;i<size;i++)
	{
		if(barr[i].bookId==id)
			return i;
	}
	return -1;
}

// Hardcoded Data
void storeHardCoded(Book* barr,int *currindex)
{
	barr[0].bookId=101;
	strcpy(barr[0].bookName,"C Programming");
	strcpy(barr[0].authorName,"Dennis");
	strcpy(barr[0].category,"Programming");
	barr[0].price=450;
	barr[0].rating=4.5;

	barr[1].bookId=102;
	strcpy(barr[1].bookName,"Java");
	strcpy(barr[1].authorName,"James");
	strcpy(barr[1].category,"Programming");
	barr[1].price=550;
	barr[1].rating=4.7;

	barr[2].bookId=103;
	strcpy(barr[2].bookName,"Python");
	strcpy(barr[2].authorName,"Guido");
	strcpy(barr[2].category,"Programming");
	barr[2].price=500;
	barr[2].rating=4.8;

	barr[3].bookId=104;
	strcpy(barr[3].bookName,"Data Structure");
	strcpy(barr[3].authorName,"Seymour");
	strcpy(barr[3].category,"Education");
	barr[3].price=650;
	barr[3].rating=4.6;

	barr[4].bookId=105;
	strcpy(barr[4].bookName,"DBMS");
	strcpy(barr[4].authorName,"Korth");
	strcpy(barr[4].category,"Database");
	barr[4].price=700;
	barr[4].rating=4.9;

	*currindex=5;
}

// Search By Book Name
int searchByBookName(Book* barr,int size,char name[])
{
	for(int i=0;i<size;i++)
	{
		if(strcmp(barr[i].bookName,name)==0)
			return i;
	}
	return -1;
}

// Add Book
void addBook(Book* barr,int *currindex,Book *book)
{
	if(*currindex>=size)
	{
		printf("Array");
		return;
	}

	barr[*currindex]=*book;
	(*currindex)++;

	printf("Book Added Successfully\n");
}

// Delete Book By ID
void deleteBookById(Book* barr,int *currindex,int id)
{
	int index=searchByBookId(barr,*currindex,id);

	if(index!=-1)
	{
		for(int i=index;i<*currindex-1;i++)
		{
			barr[i]=barr[i+1];
		}

		(*currindex)--;
		printf("Book Deleted Successfully\n");
	}
	else
	{
		printf("Book Not Found\n");
	}
}


//Update Book Data (Price & Rating)
void updateBook(Book* barr,int currindex,int id)
{
	int index=searchByBookId(barr,currindex,id);

	if(index!=-1)
	{
		printf("Enter New Price : ");
		scanf("%f",&barr[index].price);

		printf("Enter New Rating : ");
		scanf("%f",&barr[index].rating);

		printf("Book Updated Successfully\n");
	}
	else
	{
		printf("Book Not Found\n");
	}
}

// Show Books By Author
void showAuthorBooks(Book* barr,int currindex,char author[])
{
	int found=0;

	printf("\nBooks By %s\n",author);

	for(int i=0;i<currindex;i++)
	{
		if(strcmp(barr[i].authorName,author)==0)
		{
			printf("%d %s %.2f %.1f\n", barr[i].bookId, barr[i].bookName, barr[i].price, barr[i].rating);
			found=1;
		}
	}

	if(found==0)
		printf("No Books Found\n");
}

// Show Books By Category
void showCategoryBooks(Book* barr,int currindex,char category[])
{
	int found=0;

	printf("\nCategory : %s\n",category);

	for(int i=0;i<currindex;i++)
	{
		if(strcmp(barr[i].category,category)==0)
		{
			printf("%d, %s, %s, %.2f, %.1f \n", barr[i].bookId, barr[i].bookName, barr[i].authorName, barr[i].price, barr[i].rating);
			found=1;
		}
	}
	if(found==0)
		printf("No Books Found\n");
}

// Display Top 3 Books (Price + Rating)
void displaySortedBooks(Book* barr,int currindex)
{
	Book temp;

	for(int i=0;i<currindex-1;i++)
	{
		for(int j=i+1;j<currindex;j++)
		{
			if(barr[i].rating < barr[j].rating)
			{
				temp=barr[i];
				barr[i]=barr[j];
				barr[j]=temp;
			}
			else if(barr[i].rating==barr[j].rating)
			{
				if(barr[i].price < barr[j].price)
				{
					temp=barr[i];
					barr[i]=barr[j];
					barr[j]=temp;
				}
			}
		}
	}
	printf("\nTop 3 Books\n");

	for(int i=0;i<currindex && i<3;i++)
	{
		printf("%d, %s, %s, %s, %.2f, %.1f \n", barr[i].bookId, barr[i].bookName, barr[i].authorName, barr[i].category, barr[i].price, barr[i].rating);
	}
}

void main()
{
	Book* barr=malloc(sizeof(Book)*size);
	int currindex;
	storeHardCoded(barr,&currindex);
	int choice,exit;
	int id,index;
	char name[50],author[50],category[30];
	Book book;

	do
	{
		printf("\n===== BOOK MANAGEMENT SYSTEM =====\n");
		printf("1. Add Book\n");
		printf("2. Remove Book\n");
		printf("3. Search Book\n");
		printf("4. Show Author Books\n");
		printf("5. Show Category Books\n");
		printf("6. Update Book Data\n");
		printf("7. Display Sorted Books\n");
		printf("8. Display All Books\n");
		printf("9. Exit\n");

		printf("Enter Choice : ");
		scanf("%d",&choice);

		switch(choice)
		{
			case 1:
				printf("Enter Book Id Name Author Category Price Rating\n");
				scanf("%d%s%s%s%f%f",&book.bookId,book.bookName,book.authorName,book.category,&book.price,&book.rating);
				addBook(barr,&currindex,&book);
				break;

			case 2:
				printf("Enter Book Id : ");
				scanf("%d",&id);
				deleteBookById(barr,&currindex,id);
				break;

			case 3:
				printf("1.Search By Id\n2.Search By Name\n");
				int ch;
				scanf("%d",&ch);

				if(ch==1)
				{
					printf("Enter Book Id : ");
					scanf("%d",&id);

					index=searchByBookId(barr,currindex,id);

					if(index!=-1)
						printf("%s Found\n",barr[index].bookName);
					else
						printf("Book Not Found\n");
				}
				else
				{
					printf("Enter Book Name : ");
					scanf("%s",name);

					index=searchByBookName(barr,currindex,name);

					if(index!=-1)
						printf("%s Found\n",barr[index].bookName);
					else
						printf("Book Not Found\n");
				}
				break;

			case 4:
				printf("Enter Author Name : ");
				scanf("%s",author);
				showAuthorBooks(barr,currindex,author);
				break;

			case 5:
				printf("Enter Category : ");
				scanf("%s",category);
				showCategoryBooks(barr,currindex,category);
				break;

			case 6:
				printf("Enter Book Id : ");
				scanf("%d",&id);
				updateBook(barr,currindex,id);
				break;

			case 7:
				displaySortedBooks(barr,currindex);
				break;

			case 8:
				displayBooks(barr,currindex);
				break;

			case 9:
				printf("Thank You...\n");
				break;

			default:
				printf("Invalid Choice\n");
		}

		if(choice==9)
			break;

		printf("\nDo You Want To Continue (1/0): ");
		scanf("%d",&exit);

	}while(exit==1);

	free(barr);

}