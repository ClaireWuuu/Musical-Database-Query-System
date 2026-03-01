//
//  Musicial class
//  Name: Patricia Wu
//  IDE: xcode



#ifndef Musicial_h
#define Musicial_h
#include <iostream>

using namespace std;
class Musical
{
private:
    
    std::string ID; //unique key formed by The first and last letter of title and the date(mmddyy) ex:rt090999
    std::string title; //secondry key
    std::string date;//mm/dd/yy
    std::string performer;
    std::string theatre;
    double rate;
    
public:
    Musical(){ID=" ";  title = "";  date = " "; performer = ""; theatre = ""; rate = 0;}
    Musical(std::string idd, std::string tit, std::string ye, std::string perform, std::string thea, double ra)
    {
        ID = idd; title = tit; date = ye; performer = perform; theatre = thea; rate = ra;
    }
    //setter
    void setID(std::string idd){ID = idd;}
    void setTitle(std::string ti){title = ti;}
    void setDate(std::string ye){date = ye;}
    void setPer(std::string perfor){performer = perfor;}
    void setTheatre(std::string the){theatre = the;}
    void setRate(double ra){rate = ra;}
    
    //getter
    std::string getID()const{return ID;}
    std::string getTitle()const{return title;}
    std::string getDate()const{return date;}
    std::string getPerformer()const{return performer;}
    std::string getTheatre()const{return theatre;}
    double getRate () const {return rate;}
    //overLoad == for ID
    bool operator == (const std::string &right)
    {
        if(ID == right)
            return true;
        else
            return false;
    }
    bool operator < (const std::string &right)
    {
        if(ID < right)
            return true;
        else
            return false;
    }
    bool operator > (const std::string &right)
    {
        if(ID > right)
            return true;
        else
            return false;
    }
    void operator = (const Musical &rhs) {
        this->ID = rhs.ID;
        this->title = rhs.title;
        this->date= rhs.date;
        this->performer= rhs.performer;
        this->theatre= rhs.theatre;
        this->rate= rhs.rate;
    }
    friend ostream &operator << (ostream &strm, const Musical &obj)
    {
        strm << obj.ID <<";"<< obj.title<<";"<<obj.date<<";"<<obj.performer<<";"<<obj.theatre<<";"<<obj.rate
        <<endl;
        
        return strm;
    }
    
};

#endif /* Musicial_h */
