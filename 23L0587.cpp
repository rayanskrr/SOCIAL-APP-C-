#include<iostream>
#include<fstream>
using namespace std;
class helper {
public:
	static int strlength(char* str) {
		int l = 0;
		while (str[l] != '\0') {
			l++;
		}
		return l;
	}
	static int strlength(const char* str) {
		int l = 0;
		while (str[l] != '\0') {
			l++;
		}
		return l;
	}


	static char* getstringbuffer(char* buffer) {
		int l = strlength(buffer);
		char* temp = new char[l + 1];
		for (int i = 0; buffer[i] != '\0'; i++) {
			temp[i] = buffer[i];
		}
		temp[l] = '\0';

		return temp;
	}
	static bool Find(const char* myStr, const char* strToFind) {
		int count = 0;
		int track = 0;
		int l1 = strlength(myStr);
		int l2 = strlength(strToFind);
		for (int i = 0; i < l1; i++) {
			track = 0;
			if (myStr[i] == strToFind[0]) {
				track = i;
				for (int j = 0; j < l2; j++) {
					if (myStr[track] == strToFind[j]) {
						count++;
					}
					track++;

				}
			}
			if (count == l2) {
				return 1;
			}
			count = 0;

		}
		return 0;
	}
	static bool stringsEqual(const char* a, const char* b) {
		while (*a && *b) {
			if (*a != *b) {
				return false;
			}
			++a;
			++b;
		}
		return *a == *b;
	}
	static char* getWordfromBuffer(ifstream& fin) {
		char buffer[100];
		fin >> buffer;
		int l = strlength(buffer);
		char* Word = new char[l + 1];
		for (int i = 0; buffer[i] != '\0'; i++) {
			Word[i] = buffer[i];
		}
		Word[l] = '\0';
		return Word;
	}
	static char* GetBuffer(ifstream& fin) {
		char buffer[100];
		fin.getline(buffer, 99);
		int l = strlength(buffer);
		char* Word = new char[l + 1];
		for (int i = 0; buffer[i] != '\0'; i++) {
			Word[i] = buffer[i];
		}
		Word[l] = '\0';

		return Word;
	}
	static char* Concatenate(char*& s1, char*& s2) {
		int l1 = strlength(s1);
		int l2 = strlength(s2);
		int size = l1 + l2;
		char* concatenated = new char[size + 1];
		for (int i = 0; i < l1; i++) {
			concatenated[i] = s1[i];
		}
		for (int i = 0, j = l1; i < l2; i++, j++) {
			concatenated[j] = s2[i];
		}
		concatenated[size] = '\0';
		return concatenated;
	}
	static char* Concatenate(const char*& s1, char*& s2) {
		int l1 = strlength(s1);
		int l2 = strlength(s2);
		int size = l1 + l2;
		char* concatenated = new char[size + 1];
		for (int i = 0; i < l1; i++) {
			concatenated[i] = s1[i];
		}
		for (int i = 0, j = l1; i < l2; i++, j++) {
			concatenated[j] = s2[i];
		}
		concatenated[size] = '\0';
		return concatenated;
	}
	static int countDigits(int number) {
		int count = 0;
		while (number != 0) {
			count++;
			number /= 10;
		}
		return count;
	}
	static void integerToCharArray(int number, char* charArray) {
		int digitCount = countDigits(number);
		int index = digitCount - 1;
		while (number != 0) {
			charArray[index] = (number % 10) + '0';
			number /= 10;
			index--;
		}
		charArray[digitCount] = '\0';
	}

	static char* createid(int n, const char *text) {
		int count = countDigits(n);
		char*arr = new char[count + 1];
		integerToCharArray(n, arr);
		arr = helper::Concatenate(text, arr);
		return arr;
	}


};
class PostContent;
class Activities;
class Comment;
class Object;
class Date;
class Post;
class User;
class Page;
class Memory;
class Controller;
class PostContent {
public:
	virtual void printactivity() {

	}
	virtual ~PostContent() {

	}
};
class Activities:public PostContent{
private:
	int type;
	char* value;

public:
	Activities() {
		type = 0;
		value = 0;
	}
	void printactivity();
	void SetActivities(int t, char* val) {
		type = t;
		value = helper::getstringbuffer(val);
	}
	~Activities() {
		if (value) {
			delete[] value;
		}
	}
};
class Object {
private:
	char* ID;
protected:
	Post** Timeline;
public:
	void viewh();
	Object() {
		ID = 0;
		Timeline = NULL;
	}
	virtual ~Object() {
		if (ID) {
			delete[] ID;
		}
		if (Timeline) {
			for (int i = 0; Timeline[i] != NULL; i++) {
				delete[] Timeline[i];
			}
			delete[] Timeline;
		}
	}
	virtual void Getname() {

	}
	void ReadId(ifstream& fin) {
		char buffer[30];
		fin >> buffer;
		ID = helper::getstringbuffer(buffer);
	}

	void AddToTimeline(Post* ptr) {
		if (Timeline==NULL) {
			Timeline = new Post * [10];
			for (int i = 0; i < 10; i++) {
				Timeline[i] = NULL;
			}
		}
		for (int i = 0; i < 10; i++) {
			if (Timeline[i] == NULL) {
				Timeline[i] = ptr;
				break;
			}
		}
	}
	char* GetId() {
		return ID;
	}

	void ViewTimeline();
};
class Date {
private:
	int day;
	int month;
	int year;
public:
	static Date currentDate;
	static void setcurrentdate(int d, int m, int y) {
		currentDate.day = d;
		currentDate.month = m;
		currentDate.year = y;
	}
	Date(int d = 0, int m = 0, int y = 0) {
		day = d;
		month = m;
		year = y;
	}
	void readfromfile(ifstream& fin) {
		fin >> day;
		fin >> month;
		fin >> year;
		fin>>ws;
	}
	bool check1hr() {
		if (currentDate.day == day && currentDate.month == month && currentDate.year == year) {
			return true;
		}
		return false;
	}
	bool check1day() {
		if ((day ==currentDate.day - 1 && currentDate.month == month && currentDate.year == year) || (day == 31 && (currentDate.month == 1 || currentDate.month == 3 || currentDate.month == 5 || currentDate.month == 7 || currentDate.month == 8 || currentDate.month == 10 || currentDate.month == 12) && month == currentDate.month - 1 && year == currentDate.year || (day == 30 && (currentDate.month == 4 || currentDate.month == 6 || currentDate.month == 9 || currentDate.month == 11) && month == currentDate.month - 1 && year == currentDate.year))){
			return true;
		}
		else {
			return false;
		}
	}
	bool check2day() {
		 if (day == currentDate.day - 2 && month == currentDate.month && year == currentDate.year) {
        return true;
    }
		 else if (day == 30 && (currentDate.month == 1 || currentDate.month == 3 || currentDate.month == 5 || currentDate.month == 7 || currentDate.month == 8 || currentDate.month == 10 || currentDate.month == 12) && month == currentDate.month - 1 && year == currentDate.year) {
			 return true;
		 }
		 else if (day == 27 && currentDate.month == 3 && month == 2 && year == currentDate.year) {
			 return true;
		 }
		 else if (day == 29 && (currentDate.month == 4 || currentDate.month == 6 || currentDate.month == 9 || currentDate.month == 11) && month == currentDate.month - 1 && year == currentDate.year) {
			 return true;
		 }
		 else if (day == 30 && currentDate.day == 1 && month == 12 && currentDate.month == 1 && year == currentDate.year - 1) {
			 return true;
		 }
		 else if (day == 31 && currentDate.day == 2 && month == 12 && currentDate.month == 1 && year == currentDate.year - 1) {
			 return true;
		 }
		 return false;
	}
	bool check3day() {
		if (day == currentDate.day - 3 && month == currentDate.month && year == currentDate.year) {
			return true;
		}
		else if (day == 29 && (currentDate.month == 1 || currentDate.month == 3 || currentDate.month == 5 || currentDate.month == 7 || currentDate.month == 8 || currentDate.month == 10 || currentDate.month == 12) && month == currentDate.month - 1 && year == currentDate.year) {
			return true;
		}
		else if (day == 26 && currentDate.month == 3 && month == 2 && year == currentDate.year) {
			return true;
		}
		else if (day == 28 && (currentDate.month == 4 || currentDate.month == 6 || currentDate.month == 9 || currentDate.month == 11) && month == currentDate.month - 1 && year == currentDate.year) {
			return true;
		}
		else if (day == 29 && currentDate.day == 1 && month == 12 && currentDate.month == 1 && year == currentDate.year - 1) {
			return true;
		}
		else if ((day == 30 && currentDate.day == 2) || (day == 31 && currentDate.day == 3) && month == 12 && currentDate.month == 1 && year == currentDate.year - 1) {
			return true;
		}
		
		return false;
	}
	void printdate() {
		if (check1hr()) {
			cout << "(1h)";
		}
		else if (check1day()){
			cout << "(1d)";
		}
		else if (check2day()) {
			cout << "(2d)";
		}
		else if (check3day()) {
			cout << "(3d)";
		}
		else {
			cout << "(" << day << "/" << month << "/" << year << ")";
		}
		
	}
	bool compare2days() {

		if ((year == currentDate.year && month == currentDate.month && day == currentDate.day) ||
			((year == currentDate.year && month == currentDate.month && day == currentDate.day - 1) ||
			(year == currentDate.year && month == currentDate.month && day == currentDate.day - 2)))
			return true;

		if ((month == currentDate.month - 1 && ((currentDate.day == 1) && ((day == 30) || (day == 31) || (day == 29)))) ||
			(month == currentDate.month - 1 && ((currentDate.day == 2) && ((day == 30) || (day == 31)))))
			return true;

		if ((month == 12 && ((day == 31) || (day == 30)) && currentDate.month == 1 && currentDate.day == 1 && year == currentDate.year - 1)
			|| (month == 12 && (day == 31) && currentDate.month == 1 && currentDate.day == 2 && year == currentDate.year - 1))
			return true;

		return false;
	}
	bool checkformemories() {
		if (currentDate.day == day && currentDate.month == month && currentDate.year > year) {
			return true;
		}
		return false;

	}
	int return_year_diff() {
		return currentDate.year - year;
	}
};
Date Date::currentDate = 0;
class Post {
public:
	static int postcount;
private:
	char* ID;
	char* Text;
	Date shareddate;
	Object* sharedBy;
	Object** LikedBy;
	Comment** comments;
	int totallikes;
	PostContent* content;
public:
	Post() {
		postcount++;
		Text = 0;
		ID = 0;
		shareddate = 0;
		sharedBy = 0;
		LikedBy = 0;
		totallikes = 0;
		comments = NULL;
		content = NULL;
	}
	Post(char* idd, char* txt, Date dte, Object* share) {
		postcount++;
		ID = helper::getstringbuffer(idd);
		Text = helper::getstringbuffer(txt);
		sharedBy = share;
		shareddate = dte;
		LikedBy = NULL;
		totallikes = 0;
		comments = NULL;
		content = NULL;
	}
	virtual ~Post() {
		if (ID) {
			delete[] ID;
		}
		if (Text) {
			delete[] Text;
		}
		if (LikedBy) {
			delete[] LikedBy;
		}
		if (comments) {
			for (int i = 0; comments[i] != NULL; i++) {
				delete[] comments[i];
			}
			delete[] comments;
		}
		if (content) {
			delete[] content;
		}
	}
	void SetSharedBy(Object*& ptr) {
		sharedBy = ptr;
	}
	void viewpost();
	void AddLike(Object*&);
	void ReadDataFromFile(ifstream&);

	virtual void DisplayPost();
	char* GetPostID() {
		return ID;
	}
	void viewlikedby();
	void AddComment(Comment*&);
	void Addcontent(PostContent*ptr) {
		content = ptr;
	}
	Date getshareddate() {
		return shareddate;
	}
	Object* GetSharedBy() {
		return sharedBy;
	}
};
int Post::postcount = 0;
class Memory:public Post{
private:
	Post* OrignalPost;
	public:
		~Memory() {

		}
		Memory(Post*& ptr,char *id,char*txt,Date dte,Object*share):Post(id,txt,dte,share){
			OrignalPost = ptr;
		}
		void DisplayPost();

};
class Page :public Object
{
	char* Title;
public:
	Page() {
		Title = 0;
	}
	~Page() {
		if (Title) {
			delete[] Title;
		}
	}

	void ReadDataFromFile(ifstream&);
	void ListView();
	void Getname() {
		cout << Title;
	}
};
class User : public Object
{
private:
char* Fname;
char* Lname;
User** FriendList;
Page** LikedPages;
int countfriends;
int countpages;



public:
	User() {
		FriendList = NULL;
		LikedPages = NULL;
		countfriends = 0;
		countpages = 0;
		Fname = 0;
		Lname = 0;
}
	~User() {
		if (Fname) {
			delete[] Fname;
		}
		if (Lname) {
			delete[] Lname;
		}
		if (FriendList) {
			delete[] FriendList;
		}
		if (LikedPages) {
			delete[] LikedPages;
		}
	}
void viewhome();
void SeeYourMemories();
void AddFriend(User*&);
void ReadDataFromFile(ifstream&);
void LikePage(Page*&);
void ViewFriendList(); //As you displayed students of a society
void ViewLikedPages(); //iterate through pointers, call list view
void printlist();
void Getname() {
	cout << Fname << " " << Lname;
}
};


void User::ReadDataFromFile(ifstream& fin)
{
	ReadId(fin);
	char buffer[100];
	fin >> buffer;
	Fname = helper::getstringbuffer(buffer);
	fin >> buffer;
	Lname = helper::getstringbuffer(buffer);

}
void Page::ReadDataFromFile(ifstream&read)
{
	ReadId(read);
	char buffer[100];
	read >> ws;
	read.getline(buffer,101);
	Title = helper::getstringbuffer(buffer);

}

class Comment {
private:
	Object* CommentBy;
	char* Text;
	char* ID;
public:
	
	Comment() {
		CommentBy = 0;
		Text = 0;
		ID = 0;
	}
	~Comment() {
		if (Text) {
			delete[] Text;
		}
		if (ID) {
			delete[] ID;
		}
	}
	void SetValues(Object*&ptr, char* Txt, char* id) {
		CommentBy = ptr;
		Text = helper::getstringbuffer(Txt);
		ID = helper::getstringbuffer(id);
	}
	void printcomment() {
		cout << "\t\t";
		CommentBy->Getname();
		cout << ": ";
		cout<<"\"" << Text << "\"" << endl << endl;

	}
};
class Controller {
	int totalactivities;
	int totalposts;
	int totalusers;
	int totalpages;
	int totalcomments;
	User** AllUsers;
	Page** AllPages;
	Post** AllPost;
public:
	Controller() {
		totalactivities = 0;
		totalcomments = 0;
		totalposts = 0;
		totalpages = 0;
		totalusers = 0;
		AllUsers = 0;
		AllPages = 0;
		AllPost = 0;
	}
	~Controller() {
		if (AllUsers) {
			for (int i = 0; i < totalusers; i++) {
				delete[] AllUsers[i];
			}
			delete[] AllUsers;
		}
		if (AllPages) {
			for (int i = 0; i < totalpages; i++) {
				delete[] AllPages[i];
			}
			delete[] AllPages;
		}
		if (AllPost) {
			delete[] AllPost;
		}
	}
	User* SearchUserByID (const char* id) {
		for (int i = 0; i < totalusers; i++) {
			if (helper::Find(AllUsers[i]->GetId(), id)) {
				return AllUsers[i];
			}
		}
		return nullptr;
	}
	Page* SearchPageByID(const char* id) {
		for (int i = 0; i < totalpages; i++) {
			if (helper::Find(AllPages[i]->GetId(), id)) {
				return AllPages[i];
			}
		}
		return nullptr;
	}
	Post* SearchPostByID(const char* id) {
		for (int i = 0; i < totalposts; i++) {
			if (helper::Find(AllPost[i]->GetPostID(), id)) {
				return AllPost[i];
			}
		}
		return nullptr;
	}
	Object* sharedby(char* id) {
		Object* ptr = 0;
		if (id[0] == 'u') {
			ptr=SearchUserByID(id);
		}
		else if (id[0] == 'p') {
			ptr=SearchPageByID(id);
		}
		return ptr;
	}
	void LoadAllPosts(const char* filename) {
		Object* ptr;
		char* id;
		char temp[100];
		ifstream fin;
		fin.open(filename);
		fin >> totalposts;
		AllPost = new Post * [totalposts];
		for (int i = 0; i < totalposts; i++) {
			ptr = NULL;
			AllPost[i] = new Post;
			AllPost[i]->ReadDataFromFile(fin);
			fin >> temp;
			id = helper::getstringbuffer(temp);
			ptr = sharedby(id);
			AllPost[i]->SetSharedBy(ptr);
			ptr->AddToTimeline(AllPost[i]);
			delete[] id;
			while (fin>>temp&&!helper::stringsEqual(temp, "-1")) {
				ptr = NULL;
				id = helper::getstringbuffer(temp);
				ptr = sharedby(id);
				AllPost[i]->AddLike(ptr);

			}

		}
		fin.close();
	}
	
	void LoadAllUser(const char* filename) {
		ifstream fin;
		fin.open(filename);
		fin >> totalusers;
		AllUsers = new User * [totalusers];
		for (int i = 0; i < totalusers; i++) {
			AllUsers[i] = new User;
			AllUsers[i]->ReadDataFromFile(fin);
		}
		fin.close();
	}
	void LoadAllPages(const char* filename) {
		ifstream fin;
		fin.open(filename);
		fin >> totalpages;

		AllPages = new Page * [totalpages];
		for (int i = 0; i < totalpages; i++) {
			AllPages[i] = new Page;
			AllPages[i]->ReadDataFromFile(fin);
		}
		fin.close();
	}
	void LoadAllComments(const char* filename) {
		Post* postptr = NULL;
		Object* CommentBy;
		char* Text;
		char* commentid;
		char* postid;
		char* id;
		char buffer[100];
		ifstream fin;
		fin.open(filename);
		fin >> totalcomments;
		for (int i = 0; i < totalcomments; i++) {
			Comment* ptr = new Comment;
			fin >> buffer;
			commentid = helper::getstringbuffer(buffer);
			fin >> buffer;
			postid = helper::getstringbuffer(buffer);
			postptr = SearchPostByID(postid);
			postptr->AddComment(ptr);
			delete[] postid;
			postid = 0;
			fin >> buffer;
			id = helper::getstringbuffer(buffer);
			CommentBy = sharedby(id);
			fin >> ws;
			fin.clear();
			fin.getline(buffer, 99);
			Text = helper::getstringbuffer(buffer);
			ptr->SetValues(CommentBy, Text, id);
			delete[] Text;
			Text = 0;
			delete[] id;
			id = 0;


		}
	


	}
	void LinkUsersAndPages(const char* filename) {
		ifstream fin; 
		fin.open(filename);
		char* id;
		char temp[100];
		while (fin >> temp && !helper::stringsEqual(temp, "-1")) {
			id = helper::getstringbuffer(temp);
			User* Temp = SearchUserByID(id);
			delete[] id;

			while (fin >> temp && !helper::stringsEqual(temp, "-1")) {
				id = helper::getstringbuffer(temp);
				User* Friend = SearchUserByID(id);
				if (Friend) {
					Temp->AddFriend(Friend);
				}
				delete[] id;
			}

			while (fin >> temp && !helper::stringsEqual(temp, "-1")) {
				id = helper::getstringbuffer(temp);
				Page* Liked = SearchPageByID(id);
				if (Liked) {
					Temp->LikePage(Liked);
				}
				delete[] id;
			}
		}
		fin.close();
	}

	void LoadAllActvities(char const* filename) {
		int n;
		char* value;
		Post* postptr;
		ifstream fin;
		char temp[100];
		char* id;
		fin.open(filename);
		fin >> totalactivities;
		for (int i = 0; i < totalactivities; i++) {
			Activities* ptr = new Activities;
			fin >> temp;
			id = helper::getstringbuffer(temp);
			postptr = SearchPostByID(id);
			fin >> n;
			fin >> ws;
			fin.getline(temp,99);
			value = helper::getstringbuffer(temp);
			ptr->SetActivities(n, value);
			postptr->Addcontent(ptr);
			delete[]id;
			id = 0;
			delete[] value;
			value = 0;
			postptr = nullptr;	
		}
	}

	void LoadData()
	{
		LoadAllUser("Users.txt");
		LoadAllPages("Pages.txt");
		LinkUsersAndPages("Link.txt");
		LoadAllPosts("posts.txt");
		LoadAllComments("comments.txt");
		LoadAllActvities("Activities.txt");

	}
	void Run() {
		int currentday = 17, currentmonth = 4, currentyear = 2024;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "Set current system Date " << currentday << " " << currentmonth << " " << currentyear << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "\n";
		Date::setcurrentdate(currentday, currentmonth, currentyear);
		cout << "System Date: " << "\t" << currentday << "/" << currentmonth << "/" << currentyear << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		char commenttxt[] = "Thanks for the wishes";
		char commentid[] = "c14";
		cout << "Command: " << "\t" << "Set Current User (u7) " << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "\n";
		Object* currentobject = 0;
		Page* CurrentPage = SearchPageByID("p1");
		User* CurrentUser = SearchUserByID("u7");
		Post* CurrentPost = SearchPostByID("post5");
		CurrentUser->Getname(); cout << " successfully set as Current User" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command:" << "\t" << "View FriendList" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentUser->ViewFriendList();
		cout << "\n";
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command:" << "\t" << "View liked pages" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentUser->ViewLikedPages();
		cout << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command:" << "\t" << "View Timeline" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "\n";
		CurrentUser->ViewTimeline();
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "ViewLikedlist(post5)" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentPost->viewlikedby();
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		currentobject = CurrentUser;
		cout << "Command: " << "\t" << "LikePost(post5)" << endl;
		CurrentPost->AddLike(currentobject);
		cout << "Command: " << "\t" << "ViewLikedList(post5)" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentPost->viewlikedby();
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "ViewPage(p1)" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentPage->ViewTimeline();
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "View Home" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentUser->viewhome();
		cout << endl;
		CurrentPost = SearchPostByID("post4");
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "PostComment(post4,Good Luck for your Result)" << endl;
		cout << "Command: " << "\t" << "ViewPost(post4)" << endl << endl;
		CurrentPost->DisplayPost();
		cout<<endl << endl;
		CurrentPost = SearchPostByID("post8");
		currentobject = CurrentUser;
		Comment* new_comment = new Comment;
		new_comment->SetValues(currentobject, commenttxt, commentid);
		CurrentPost->AddComment(new_comment);
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "PostComment(post8,Thanks for the wishes)" << endl;
		cout << "Command: " << "\t" << "ViewPost(post8)" << endl << endl;
		cout << endl << endl;
		CurrentPost->DisplayPost();
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "SeeYourMemories()" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentUser->SeeYourMemories();
		CurrentPost = SearchPostByID("post10");
		char txt[] = "Never thought I will be specialist in this field";
		Memory* ptr = new Memory(CurrentPost, helper::createid(Post::postcount,"post"),txt,Date::currentDate, CurrentUser);
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		cout << "Command: " << "\t" << "ShareMemory(post10, Never thought  I will be specialist in this field...) " << endl;
		cout << "Command: " << "\t" << "ViewTimeline" << endl;
		cout << "-------------------------------------------------------------------------------------------------" << endl;
		CurrentUser->AddToTimeline(ptr);
		CurrentUser->ViewTimeline();
		






	}
};
void User::AddFriend(User*&obj)
{
	if (FriendList == NULL) {
		FriendList = new User * [10];
	}
	FriendList[countfriends++] = obj;
}
void User::LikePage(Page*&obj)
{
	if (LikedPages == NULL) {
		LikedPages = new Page * [10];
	}
	LikedPages[countpages] = obj;
	countpages++;

}
void Post::AddLike(Object*& ptr) {
	if (!LikedBy) {
		LikedBy = new Object * [10];
	}
	LikedBy[totallikes++] = ptr;
}
void Post::AddComment(Comment*&CommentBy)
{
	if (!comments) {
		comments = new Comment*[10];
		for (int i = 0; i < 10; i++) {
			comments[i] = NULL;
		}
	}
	for (int i = 0; i < 10; i++) {
		if (comments[i] == NULL) {
			comments[i] = CommentBy;
			break;
		}
	}
	
}
void User::ViewFriendList()
{
	if (FriendList) {
		cout << Fname << " " << Lname << " " << "-Friendslist" << endl;
		for (int i = 0; i < countfriends; i++) {
			FriendList[i]->printlist();
		}
	}
	else {
		cout << "User has no liked pages " << endl;
	}
}
void Page::ListView()
{
	cout << GetId() << '-';
	cout << Title;
	cout << endl;
}
void User::ViewLikedPages()
{
	if (LikedPages) {
		cout << Fname << " " << Lname << " " << "-Liked Pages" << endl << endl;
		for (int i = 0; i < countpages; i++) {
			LikedPages[i]->ListView();
		}
	}
	else {
		cout << "User has no liked pages " << endl;
	}
}
void Post::viewpost() {
	cout << " ";
	if (content != NULL) {
		content->printactivity();
	}
	shareddate.printdate();
	cout << "\n\n";
	cout << "\"" << Text << "\"";
	cout << endl << endl;
	if (comments != NULL) {
		for (int i = 0; comments[i]!=NULL; i++) {
			comments[i]->printcomment();
		}

	}
}
void Post::DisplayPost() {
		cout << "---";
		sharedBy->Getname();
		viewpost();
	}
void Memory::DisplayPost() {
	cout << "~~~";
	Post::GetSharedBy()->Getname();
	cout << "shared a memory";
	viewpost();
	cout << "\t" << "~~~ " << OrignalPost->getshareddate().return_year_diff()<< " years ago" << " ~~~" << endl;
	cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
	
	OrignalPost->DisplayPost();
	


}
void Object::ViewTimeline() {
	if (Timeline) {

		for (int i = 0; Timeline[i] != NULL; i++) {
			Timeline[i]->DisplayPost();
		}
	}
	else {
		Getname();
		cout << " Doesnt have a timeline " << endl;
	}
}
void Post::viewlikedby()
{
	if (LikedBy) {
		cout << "Post Liked By: " << endl;
		for (int i = 0; i < totallikes; i++) {
			cout << LikedBy[i]->GetId() << "-";
			LikedBy[i]->Getname();
			cout << endl;
		}
	}
	else {
		cout << "Post has no likes" << endl;
	}
}
void Post::ReadDataFromFile(ifstream & fin) {
		char buffer[100];
		fin >> buffer;
		ID = helper::getstringbuffer(buffer);
		shareddate.readfromfile(fin); 
		char* Temp = helper::getWordfromBuffer(fin);
		Text = helper::GetBuffer(fin);
		Text = helper::Concatenate(Temp, Text);
		delete[] Temp;
	}
void User::printlist()
{
	cout << GetId() << "-" << Fname << " " << Lname << endl;
}
void Object::viewh() {
	Date temp;
	if (Timeline) {
		for (int i = 0; Timeline[i]!=NULL; i++) {	 
				temp = Timeline[i]->getshareddate();
				if (temp.compare2days()) {
					Timeline[i]->DisplayPost();
				}
		}
	}
}

void User::viewhome()
{
	cout << Fname << " " << Lname << "-" << "Homepage" << endl << endl;
	viewh();
	for (int i = 0; i < countfriends; i++) {
		FriendList[i]->viewh();
	}
	for (int i = 0; i < countpages; i++) {
		LikedPages[i]->viewh();
	}


}
void User::SeeYourMemories()
{
	cout << "We hope you enjoy looking back and sharing your memories on Facebook, from the most recent to those long ago. \n" << endl;
	Date temp;
	if (Timeline) {
		for (int i = 0; Timeline[i] != NULL; i++) {
			temp = Timeline[i]->getshareddate();
			if (temp.checkformemories()) {
				cout << "On this day " << endl << temp.return_year_diff() << " years ago " << endl << endl;
				Timeline[i]->DisplayPost();
			}
		}
	}
	else {
		Getname();
		cout << " Doesnt have any memories " << endl;
	}
}
void Activities::printactivity() {
	if (type == 1) {
		cout << " is Feeling";
	}
	else if (type == 2) {
		cout << " is Thinking about";
	}
	else if (type == 3) {
		cout << " is Making";
	}
	else {
		cout << " is Celebrating";
	}
	cout << " ";
	cout << value;
}
	  int main() { 
	Controller mainApp;
	mainApp.LoadData();
	mainApp.Run();
		  return 0;
	  }

	  