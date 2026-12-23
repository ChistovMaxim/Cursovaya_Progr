#pragma once

struct Color{
    int red = 0;
    int green = 0;
    int blue = 0; 
    
    bool IsValid() const{
        return
            red >=0 && red <=255 &&
            green >=0 && green <=255 &&
            blue >=0 && blue <=255;
    }
};
