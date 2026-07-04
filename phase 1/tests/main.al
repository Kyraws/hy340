int main(){
    local x=0;
    result=false;
    for(i=0;i<15;i++){
        x=x+1;
        if(x==7 and (i==7 or result==true)){
            result=true;
           break;
        }
        else{
            result=false;
            continue;
        }
    }
}