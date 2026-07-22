#include "Project/UtilityFunction.hpp"  
/// <summary> Get application path </summary>
/// <return> String value application path </return>
std::string UtilityFunction::GetApplicationPath()
{
    //Get excutable path
    char buffer[MAX_PATH];
    GetModuleFileNameA(nullptr,buffer,MAX_PATH);
    std::cout << buffer << std::endl;
    
    //Get application path
    std::string str(buffer);
    int count = 0;
    for (int i = str.length() - 1; i >= 0; i--)
    {
        if(str.at(i) == '\\'){
            if(count <= 1){
                str.erase(str.begin()+i, str.end());
                ++count;
            }
            else{
                str.insert(i, 1, '\\');
                --i;
            }
        }
    }

    return str;
}
