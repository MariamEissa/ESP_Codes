clear;
clc();

filename = "/home/mariam/sensor_data.csv";

old_num = 0;

while %t  
   
    data = csvRead(filename);
   
    time = data(:,1);
   z = data(:,2);
    
    num = length(time);
    
    if num > old_num
      
      // clf;
        
        condtion = time <= 0.15;
        time_cond = time(condtion);
         z_cond = z(condtion);
        //plot(time_cond, z_cond);
         plot(time, z);
        title("Piezo Z");
        xlabel("Time (s)");
        ylabel("Z (m/s2)");
             
        old_num = num;
    end

  // sleep(200); 
end
