#include <iostream>
#include <string>
using namespace std;
class Post
{
public:
    string posterLastName; // last name of the person who posted
    int messageId;         // unique per poster
    string date;           // format: YYYYMMDD
    string time;           // format: HHMM
    string message;        // full post text (may contain hashtags)
    bool isDeleted;        // true if post is deleted
    // Constructors
    Post();
};

Post :: Post() //setting intial conditions for object when created.
{
    posterLastName = "";
    messageId = 0;
    date = "";
    time = "";
    message = "";
    isDeleted = false;
}

class Person
{
public:
    string lastName;
    // Follow relationships
    string follows[10]; // last names this person follows
    int numFollows;
    // Post references (indices into Postings.posts)
    int outgoingPostIdx[500];
    int numOutgoing;
    int incomingPostIdx[500];
    int numIncoming;
    // Constructors
    Person();
    // Utility prototypes
    bool followsPerson(const string &lastName) const;
};

Person :: Person() //setting the initial conditions
{
    numFollows = 0;
    numOutgoing = 0;
    numIncoming = 0;
}

bool Person :: followsPerson(const::string &lastName) const
{
    for (int i = 0; i < numFollows; i++)
    {
        if(follows[i] == lastName)
        {
            return true;
        }
    }
    return false;
}

class Postings
{
public:
    Post posts[500];
    int numPosts;
    // Constructors
    Postings();
    // Post management
    int addPost(const Post &p);
    int findPost(const string &posterLastName, int messageId) const;
    void deletePost(int postIndex);
};

Postings :: Postings()
{
    numPosts = 0;
}

int Postings :: addPost(const Post &p)
{
    posts[numPosts] = p;
    numPosts++;
    return numPosts - 1;
}

int Postings :: findPost(const string &posterLastName, int messageID) const
{
    for(int i = 0; i < numPosts; i++)
    {
        if(posts[i].posterLastName == posterLastName && posts[i].messageId == messageID)
        {
            return i;
        }
    }
    return -1;
}

void Postings :: deletePost(int postIndex)
{
    if (postIndex >= 0 && postIndex < numPosts)
    {
        posts[postIndex].isDeleted = true;
    }
}

class SocialMediaSystem
{
public:
    Person persons[100];
    int numPersons;
    Postings postings;
    // Constructors
    SocialMediaSystem();
    // Person management
    int findPerson(const string &lastName) const;
    // Command handlers
    void addPost(const string &posterLastName,
                 int messageId,
                 const string &date,
                 const string &time,
                 const string &message);
    void deletePost(const string &posterLastName,
                    int messageId);
    void printPerson(const string &lastName) const;
    void searchHashtag(const string &hashtag) const;
    void statistics(int k) const;
    // Helpers
    bool isEarlier(const Post &a, const Post &b) const;
};

SocialMediaSystem :: SocialMediaSystem()
{
    numPersons = 0;
}

int SocialMediaSystem :: findPerson(const string &lastName) const
{
    for(int i = 0; i < numPersons; i++)
    {
        if(persons[i].lastName == lastName)
        {
            return i;
        }
    }
    return -1;
}

void SocialMediaSystem :: addPost(const string &posterLastName, int messageId, const string &date, const string &time, const string &message)
{
    // create and set the values of the post, then store the post in the array, then find the poster
    Post p;
    p.posterLastName = posterLastName;
    p.messageId = messageId;
    p.date = date;
    p.time = time;
    p.message = message;
    p.isDeleted = false;

    int postIndex = postings.addPost(p);
    int posterIndex = findPerson(posterLastName);

    

    if(posterIndex == -1)
    {
        return;
    }

    persons[posterIndex].outgoingPostIdx[persons[posterIndex].numOutgoing++] = postIndex; // gotten from chat

    for(int i = 0; i < numPersons; i++)
    {
        if(persons[i].followsPerson(posterLastName))
        {
            persons[i].incomingPostIdx[persons[i].numIncoming++] = postIndex; //also got from chat DON'T FORGET TO LIST
        }
    }
}

void SocialMediaSystem :: deletePost(const string &lastName, int messageId)
{
    int postIndex = postings.findPost(lastName, messageId);
    
    if(postIndex != -1)
    {
        postings.deletePost(postIndex);
    }
}

void SocialMediaSystem :: printPerson(const string &lastName) const
{
    int personIndex = findPerson(lastName);

    if(personIndex == -1)
    {
        return;
    }
    cout << "PERSON " << lastName << endl;
    cout << "OUTGOING:" << endl;

    int tempIdx[500];
    int count = 0;

    for (int i = 0; i < persons[personIndex].numOutgoing; i++)
    {
        int postIdx = persons[personIndex].outgoingPostIdx[i];

        if (postings.posts[postIdx].isDeleted == false)
        {
            tempIdx[count] = postIdx;
            count++;
        }
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            Post p1 = postings.posts[tempIdx[i]];
            Post p2 = postings.posts[tempIdx[j]];

            if (isEarlier(p2, p1))
            {
                int temp = tempIdx[i];
                tempIdx[i] = tempIdx[j];
                tempIdx[j] = temp;
            }
        }
    }

    for (int i = 0; i < count; i++)
    {
        Post p = postings.posts[tempIdx[i]];

        cout << p.posterLastName << " (" << p.messageId << ") [" << p.date << " " << p.time << "]: " << p.message << endl;
    }
    cout << "INCOMING:" << endl;
    count = 0;

    for (int i = 0; i < persons[personIndex].numIncoming; i++)
    {
        int postIdx = persons[personIndex].incomingPostIdx[i];

        if (postings.posts[postIdx].isDeleted == false)
        {
            tempIdx[count] = postIdx;
            count++;
        }
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            Post p1 = postings.posts[tempIdx[i]];
            Post p2 = postings.posts[tempIdx[j]];

            if (isEarlier(p2, p1))
            {
                int temp = tempIdx[i];
                tempIdx[i] = tempIdx[j];
                tempIdx[j] = temp;
            }
        }
    }

    for (int i = 0; i < count; i++)
    {
        Post p = postings.posts[tempIdx[i]];

        cout << p.posterLastName << " (" << p.messageId << ") [" << p.date << " " << p.time << "]: " << p.message << endl;
    }
}

void SocialMediaSystem :: searchHashtag(const string &hashtag) const
{
    int matchedIdx[500];
    int matchCount = 0;

    for(int i = 0; i < postings.numPosts; i++)
    {
        const Post &p = postings.posts[i];

        if(p.isDeleted)
        {
            continue;
        }
        string message = p.message;
        size_t pos = message.find(hashtag);

        while(pos != string:: npos)
        {
            bool valBefore = false;
            bool valAfter = false;

            if(pos == 0)
            {
                valBefore = true;
            }
            else if(message[pos -1] == ' ')
            {
                valBefore = true;
            }

            int len = hashtag.length();

            if (pos + len >= message.length())
            {
                valAfter = true;
            }
            else if (message[pos + len] == ' ' || message[pos + len] == '\r')
            {
                valAfter = true;
            }

            if(valBefore == true && valAfter == true)
            {
                matchedIdx[matchCount++] = i;
                break;
            }

            pos = message.find(hashtag, pos + 1);
        }
    }

    for(int i = 0; i < matchCount - 1; i++)
    {
        for(int j = i + 1; j < matchCount; j++)
        {
            if(!isEarlier(postings.posts[matchedIdx[i]], postings.posts[matchedIdx[j]]))
            {
                int temp = matchedIdx[i];
                matchedIdx[i] = matchedIdx[j];
                matchedIdx[j] = temp;
            }
        }
    }
    cout << "POSTS WITH " << hashtag << endl;

    for(int i = 0; i < matchCount; i++)
    {
        const Post &p = postings.posts[matchedIdx[i]];

        cout<< p.posterLastName << " (" << p.messageId << ") [" << p.date << " " << p.time << "]: " << p.message << endl;
    }
}

void SocialMediaSystem :: statistics(int k) const //ALL AI
{
    if(numPersons == 0)
    {
        return;
    }

    int limit;
    if(k < numPersons)
    {
        limit = k;
    }
    else
    {
        limit = numPersons;
    }

    int counts[100];
    int indices[100];

    for(int i = 0; i < numPersons; i++)
    {
        counts[i] = 0;
        indices[i] = i;
        for(int j = 0; j < persons[i].numOutgoing; j++)
        {
            int postIdx = persons[i].outgoingPostIdx[j];
            if(postings.posts[postIdx].isDeleted == false)
            {
                counts[i]++;
            }
        }
    }

    for(int i = 0; i < numPersons - 1; i++)
    {
        for(int j = i + 1; j < numPersons; j++)
        {
            int idx1 = indices[i];
            int idx2 = indices[j];

            if(counts[idx2] > counts[idx1])
            {
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
            else if (counts[idx2] == counts[idx1])
            {
                if (persons[idx2].lastName < persons[idx1].lastName)
                {
                    int temp = indices[i];
                    indices[i] = indices[j];
                    indices[j] = temp;
                }
            }
        }
    }
    cout << "TOP " << k << " ACTIVE POSTERS" << endl;

    for(int i = 0; i < limit; i++)
    {
        cout << i + 1 << ") " << persons[indices[i]].lastName << " " << counts[indices[i]] << endl;
    }

    for(int i = 0; i < numPersons; i++)
    {
        counts[i] = 0;
        indices[i] = i;

        for(int j = 0; j < persons[i].numIncoming; j++)
        {
            int postIdx = persons[i].incomingPostIdx[j];

            if (postings.posts[postIdx].isDeleted == false)
            {
                counts[i]++;
            }
        }
    }
    for (int i = 0; i < numPersons - 1; i++)
    {
        for (int j = i + 1; j < numPersons; j++)
        {
            int idx1 = indices[i];
            int idx2 = indices[j];

            if (counts[idx2] > counts[idx1])
            {
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
            else if (counts[idx2] == counts[idx1])
            {
                if (persons[idx2].lastName < persons[idx1].lastName)
                {
                    int temp = indices[i];
                    indices[i] = indices[j];
                    indices[j] = temp;
                }
            }
        }
    }
    cout << "TOP " << k << " RECEIVERS" << endl;

    for (int i = 0; i < limit; i++)
    {
        cout << i + 1 << ") " << persons[indices[i]].lastName << " " << counts[indices[i]] << endl;
    }

    for (int i = 0; i < numPersons; i++)
    {
        counts[i] = 0;
        indices[i] = i;

        for (int j = 0; j < numPersons; j++)
        {
            if (persons[j].followsPerson(persons[i].lastName))
            {
                counts[i]++;
            }
        }
    }

    for (int i = 0; i < numPersons - 1; i++)
    {
        for (int j = i + 1; j < numPersons; j++)
        {
            int idx1 = indices[i];
            int idx2 = indices[j];

            if (counts[idx2] > counts[idx1])
            {
                int temp = indices[i];
                indices[i] = indices[j];
                indices[j] = temp;
            }
            else if (counts[idx2] == counts[idx1])
            {
                if (persons[idx2].lastName < persons[idx1].lastName)
                {
                    int temp = indices[i];
                    indices[i] = indices[j];
                    indices[j] = temp;
                }
            }
        }
    }
    cout << "TOP " << k << " MOST FOLLOWED" << endl;
    for (int i = 0; i < limit; i++)
    {
        cout << i + 1 << ") " << persons[indices[i]].lastName << " " << counts[indices[i]] << endl;
    }
}

bool SocialMediaSystem :: isEarlier(const Post &a, const Post &b) const //done myself
{
    if(a.date < b.date)
    {
        return true;
    }

    else if(a.date == b.date && a.time < b.time)
    {
        return true;
    }
    else{
        return false;
    }
}

int main()
{
    SocialMediaSystem sys;
    int N;
    cin >> N;
    sys.numPersons = N;
    for (int i = 0; i < N; i++)
    {
        cin >> sys.persons[i].lastName;
        int k;
        cin >> k;
        for (int j = 0; j < k; j++)
            cin >> sys.persons[i].follows[sys.persons[i].numFollows++];
    }
    int C;
    cin >> C;
    while (C--)
    {
        char cmd;
        cin >> cmd;
        if (cmd == 'A')
        {
            string ln, d, t, msg;
            int id;
            cin >> ln >> id >> d >> t;
            cin.ignore();
            getline(cin, msg);
            sys.addPost(ln, id, d, t, msg);
        }
        else if (cmd == 'D')
        {
            string ln;
            int id;
            cin >> ln >> id;
            sys.deletePost(ln, id);
        }
        else if (cmd == 'P')
        {
            string ln;
            cin >> ln;
            sys.printPerson(ln);
        }
        else if (cmd == 'S')
        {
            string tag;
            cin >> tag;
            sys.searchHashtag(tag);
        }
        else if (cmd == 'X')
        {
            int k;
            cin >> k;
            sys.statistics(k);
        }
    }
    return 0;
}
