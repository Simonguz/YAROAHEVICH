#include <iostream> 
#include <string> 
#include <regex>
#include <vector>
#include <map>
#include <boost/spirit/include/qi.hpp>
#include <boost/fusion/include/adapt_struct.hpp>

namespace qi = boost::spirit::qi; // ввод и парсинг текста 
namespace ascii = boost::spirit::ascii; // разные символы 
using namespace std;

/*  INI - файл 
[database]
host = 127.0.0.1
port = 5432
user = admin
password = secret_pass

[app]
debug = true
max_connections = 100
log_path = /var/log/app.log
*/

struct KeyValue{
    string key;
    string value;    
}
struct Section{
    string name;
    vector<KeyValue> pairs; // пары ключ значение 
}

BOOST_FUSION_ADAPT_STRUCT(KeyValue, key, value)
BOOST_FUSION_ADAPT_STRUCT(Section, name, pairs)


void replace_years(const string &text){
    // \b -начало первая две цифры года 19 или 20 , потом две любые цифры \b конец 
    regex year_regex(R"(\b(19|20)\d{2}\b)");
    string result = regex_replace(text, year_regex, "****");
    cout << result << endl;
    
}
int main(){
    cout << "hello world" << endl;
    replace_years("В 1999 году был создан C++99, а в 2020 году вышел новый стандарт. В 1985 году...");
    return 0;
}