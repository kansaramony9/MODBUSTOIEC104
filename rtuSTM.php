<?php
//check if request method is POST
if ($_SERVER["REQUEST_METHOD"] == "POST")
{
        //Receive Jason Data
        $content = trim(file_get_contents("php://input"));
        
        //Attempt to decode the incoming RAW post data from JSON.
        $RTUData = json_decode($content, true);
        
        //If json_decode failed, the JSON is invalid.
        if(!is_array($RTUData))
        {
                $error = "Receivd invalid Json error";
                
                //file_put_contents("log/pds.txt",date("Y/m/d h:i:sa") . $error ."\r\n",FILE_APPEND);
                throw new Exception('Received content contained invalid JSON!');
        }
        
        $DeviceId = $RTUData["DeviceId"];
        
        if($DeviceId == "DR00014") // ongc
        {
                // $Meter1Data = json_decode($RTUData["Meter1Data"], true);
                // if(!is_array($Meter1Data))
                // {
                        // $error = "Receivd invalid Json for Meter1Data error";
                        
                        // //file_put_contents("log/pds.txt",date("Y/m/d h:i:sa") . $error ."\r\n",FILE_APPEND);
                        // throw new Exception('Received content contained invalid JSON for Meter1Data!');
                // }
                $para1 = $RTUData["Meter1Data"]["p0"];
                $para2 = $RTUData["Meter1Data"]["p1"];
                $para3 = $RTUData["Meter1Data"]["p2"];
                $para4 = $RTUData["Meter1Data"]["p3"];
                $fault1 = $RTUData["Meter1Data"]["FaultFlag1"];
                
                // $Meter2Data = json_decode($RTUData["Meter2Data"], true);
                // if(!is_array($Meter2Data))
                // {
                        // $error = "Receivd invalid Json for Meter2Data error";
                        
                        // //file_put_contents("log/pds.txt",date("Y/m/d h:i:sa") . $error ."\r\n",FILE_APPEND);
                        // throw new Exception('Received content contained invalid JSON for Meter2Data!');
                // }
                
                $para5 = $RTUData["Meter2Data"]["p0"];
                $para6 = $RTUData["Meter2Data"]["p1"];
                $para7 = $RTUData["Meter2Data"]["p2"];
                $para8 = $RTUData["Meter2Data"]["p3"];
                
                $para1=$para1/1000;
                $para2=$para2/1000;
                $para3=$para3/1000;
                $para4=$para4/1000;
                $para5=$para5/1000;
                $para6=$para6/1000;
                $para7=$para7/1000;
                $para8=$para8/1000;
                
                $para1=round($para1,3);
                $para2=round($para2,3);
                $para3=round($para3,3);
                $para4=round($para4,3);
                $para5=round($para5,3);
                $para6=round($para6,3);
                $para7=round($para7,3);
                $para8=round($para8,3);
                
                //shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6|$para7|$para8|$fault1' > /home/root/ongc.txt");
                shell_exec("echo -n '$para1,$para2,$para5,$para6' > /www/pages/iec104/data_text/id1.txt");
                exec("echo -n 2 > /home/root/dipongc.txt");
                exec("echo -n 1 > /home/root/updateongc.txt");
                
                echo done;
                
                shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=28'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
                shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=28'&'rtuid=2'&'p0=$para5'&'p1=$para6'&'p2=$para7'&'p3=$para8");
        }
        //Code added by Jay End--------------
}                                 
else
{
        echo "not a posty data";
}
?>
