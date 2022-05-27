<?php
$id = $_GET["id"];
$p1 = $_GET["mw"];                                                               
$p2 = $_GET["mvar"];                                                               
$p3 = $_GET["p3"];                                                               
$p4 = $_GET["p4"];
$p5 = $_GET["temp"];
$p6 = $_GET["ghi"];

if ($_SERVER["REQUEST_METHOD"] == "GET")                                                                                                                                                                   
{
	$uri = str_replace("&","'&'",$_SERVER[REQUEST_URI]);
	shell_exec("curl -m 10 http://124.123.122.157:85".$uri);
	//shell_exec("echo `date`':curl -m 10 http://124.123.122.157:85".$uri."' > /www/pages/get.txt");
		
}else{
	$content = trim(file_get_contents("php://input"));                                                                                                                                                      
                                                                                                                                                                                                            
    	//Attempt to decode the incoming RAW post data from JSON.                                                                                                                                               
	$d = json_decode($content, true);

	shell_exec("curl -X POST -H \"Content-Type: application/json\" -d '".json_encode($d)."' http://124.123.122.157:85/rtu.php");
	//shell_exec("echo `date`':curl -X POST -H \"Content-Type: application/json\" -d \'".json_encode($d)."\' http://124.123.122.157:85/rtu.php' > /www/pages/post.txt");


}

if($id == "DR1503026") // ZODIAc solar
{
	$p1=$p1;
	$p2=$p2;
	$p3=$p3;
	$p4=$p4;
	$p5=$p5;
	$p6=$p6;

	echo $p1;
	shell_exec("echo -n '$p1|$p2|$p3|$p4|$p5|$p6' > /home/root/zodiac.txt");
	exec("echo -n 2 > /home/root/dip12.txt");
	exec("echo -n 1 > /home/root/update12.txt");
	echo done;
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=47'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4");
	//shell_exec("curl -m 10 124.123.122.157:85/rtu.php?id=6'&'p1=$p1'&'p2=$p2'&'p3=$p3'&'p4=$p4");
}

if($id == 4)///hpcl mittal
{
	$p1=$p1/1000;
	$p2=$p2/1000;
	shell_exec("echo -n '$p1|$p2|' > /home/root/data.txt");
	exec("echo -n 2 >/home/root/dip2.txt");
	exec("echo -n 1 >/home/root/update2.txt");
	echo done;
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=16'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=3'&'p1=$p1'&'p2=$p2");

}

if($id == 1) // Avtar Solar
{
//$p1=$p1*0.007;
//$p2=$p2*0.007;
	shell_exec("echo -n '$p1|$p2|' >/home/root/first.txt");
	exec("echo -n 2 >/home/root/dip.txt");
	exec("echo -n 1 >/home/root/update.txt");
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=15'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=1'&'p1=$p1'&'p2=$p2");
}
if($id == 2) // Yantra 
{
//$p1 = ($p1 * 0.012);
//$p2 = ($p2 * 0.012);
	shell_exec("echo -n '$p1|$p2|' >/home/root/first1.txt");
	exec("echo -n 2 >/home/root/dip1.txt");
	exec("echo -n 1 >/home/root/update1.txt");
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=17'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=2'&'p1=$p1'&'p2=$p2");
}
if($id == 5) // Universal
{
	shell_exec("echo -n '$p1|$p2|' >/home/root/data2.txt");
	exec("echo -n 2 >/home/root/dip3.txt");
	exec("echo -n 1 >/home/root/update3.txt");
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=18'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=4'&'p1=$p1'&'p2=$p2");
}
if($id == 7) //green
{
    $p1=$p1/1000;
	$p2=$p2/1000;	
	$p3=$p3/1000;	
	$p4=$p4/1000;	
	
	shell_exec("echo -n '$p1|$p2|$p4|$p3|' >/home/root/green.txt");
	exec("echo -n 2 >/home/root/dip5.txt");
	exec("echo -n 1 >/home/root/update5.txt");
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=9'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=$p3'&'p3=$p4");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=5'&'p1=$p1'&'p2=$p2'&'p3=$p3'&'p4=$p4");
}
if($id == 8)
{
    $p1=$p1;
	$p2=$p2;	
	
	shell_exec("echo -n '$p1|$p2|' > /home/root/railwaydata.txt");
	exec("echo -n 2 >/home/root/dip8.txt");
	exec("echo -n 1 >/home/root/update8.txt");

}
if($id == "DR00035" ) //arvind
{
	$p1=0 - $p1/1000;
	$p2=0 - $p2/1000;	
	$p1 = round($p1,4);
	$p2 = round($p2,4);
	shell_exec("echo -n '$p1|$p2|' >/home/root/arvind.txt");
	exec("echo -n 2 >/home/root/dip6.txt");
	exec("echo -n 1 >/home/root/update6.txt");
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=13'&'rtuid=1'&'p0=$p1'&'p1=$p2'&'p2=0'&'p3=0");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=7'&'p1=$p1'&'p2=$p2");
}
//check if request method is POST                                                                                                                                                                           
if ($_SERVER["REQUEST_METHOD"] == "POST")                                                                                                                                                                   
{                                                                                                                                                                                                           
//Receive Jason Data                                                                                                                                                                                        
    $content = trim(file_get_contents("php://input"));                                                                                                                                                      
                                                                                                                                                                                                            
    //Attempt to decode the incoming RAW post data from JSON.                                                                                                                                               
    $d = json_decode($content, true);                                                                                                                                                                       
                                                                                                                                                                                                            
    //If json_decode failed, the JSON is invalid.                                                                                                                                                           
    if(!is_array($d))                                                                                                                                                                                       
    {                                                                                                                                                                                                       
$error = "Receivd invalid Json error";                                                                                                                                                                      
       //file_put_contents("log/pds.txt",date("Y/m/d h:i:sa") . $error ."\r\n",FILE_APPEND);                                                                                                                
        throw new Exception('Received content contained invalid JSON!');                                                                                                                                    
                                                                                                                                                                                                            
    }                                                                                                                                                                                                       
$id = $d["deviceid"];                                                                                                                                                                                       
$para1 = $d["MW-1"];                                                                                                                                                                                        
$para2 = $d["MVAR-1"];                                                                                                                                                                                      
$para3 = $d["KWH Import-1"];                                                                                                                                                                                
$para4 = $d["KWH Export-1"];                                                                                                                                                                                
$para5 = $d["GHI"];                                                                                                                      
$para6 = $d["AMB"];
$para7 = $d["rty-2"];//vijapura                                                                                                                      
$para8 = $d["WHI-2"];//vijapura
$para9 = $d["MW-2"];                                                                                                                                                                                        
$para10 = $d["MVAR-2"];                                                                                                                                                                                      
$para11 = $d["KWH Import-2"];                                                                                                                                                                                
$para12 = $d["KWH Export-2"];                                                                                                                                                                                


if($id == "DRTEST") // For RTU Test,Not used for customer                 
{                                        
	$para1=$para1/1000;
	$para2=$para2/1000; 
	$para3=$para3/1000;                                   
	$para4=$para4/1000;                                            
																 
	$para1=round($para1,4);                           
	$para2=round($para2,4);
	$para3=round($para3,4);                          
	$para4=round($para4,4);
	shell_exec("echo -n '$para1|$para2|$para3|$para4|' > /home/root/drtest.txt");
	echo done;                                                              
}
if($id == "DR00012") // khadol                                       
{                                                                               
	$para1=$para1/1000;                                                             
	$para2=$para2/1000;                                                        
	$para3=$para3/1000;                                                             
	$para4=$para4/1000;                                                             
																					
	$para1=round($para1,4);                                                         
	$para2=round($para2,4);                                                         
	$para3=round($para3,4);                                                    
	$para4=round($para4,4);                                                         
	shell_exec("echo -n '$para1|$para2|$para3|$para4|' > /home/root/khadol.txt");    
	exec("echo -n 2 > /home/root/dip9.txt");                                    
	exec("echo -n 1 > /home/root/update9.txt");                                     
	echo done;                                                                      
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=3'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=11'&'p1=$para1'&'p2=$para2'&'p3=$para3'&'p4=$para4");
} 
if($id == "DR00011") // babsar                                               
{                                                                            
	$para1=$para1/1000;                                                          
	$para2=$para2/1000;                        
	$para3=$para3/1000;                                            
	$para4=$para4/1000;                            
													  
	$para1=round($para1,4);                                                     
	$para2=round($para2,4);                                                     
	$para3=round($para3,4);                                                     
	$para4=round($para4,4);                                                     
	shell_exec("echo -n '$para1|$para2|$para3|$para4|' > /home/root/babsar.txt");
	exec("echo -n 2 > /home/root/dip7.txt");                                    
	exec("echo -n 1 > /home/root/update7.txt");                                 
	echo done;                                                                  
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=26'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=13'&'p1=$para1'&'p2=$para2'&'p3=$para3'&'p4=$para4");
}
if($id == "DR00010") // bhordu                                       
{                                                                               
	$para1=$para1/1000;                                                             
	$para2=$para2/1000;                                                        
	$para3=$para3/1000;                                                             
	$para4=$para4/1000;                                                             
																					
	$para1=round($para1,4);                                                         
	$para2=round($para2,4);                                                         
	$para3=round($para3,4);                                                    
	$para4=round($para4,4);                                                         
	shell_exec("echo -n '$para1|$para2|$para3|$para4|' > /home/root/bhordu.txt");    
	exec("echo -n 1 > /home/root/dip8.txt");                                    
	exec("echo -n 1 > /home/root/update8.txt");                                     
	echo done;                                                                      
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=27'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=12'&'p1=$para1'&'p2=$para2'&'p3=$para3'&'p4=$para4");
} 
//Code added by Jay Begin--------------
if($id == "DR00003") // AIA                                        
{   
	$para3 = $d["RAW MW-1"];                                                                                                                                                                                
	$para4 = $d["RAW MVAR-1"]; 

	$para1=$para1/1000;                                                             
	$para2=$para2/1000;                                                                                                                    
																					
	$para1=round($para1,4);                                                         
	$para2=round($para2,4);                                                         
	$para3=round($para3,4);                                                    
	$para4=round($para4,4);                                                         
	shell_exec("echo -n '$para1|$para2|$para3|$para4|' > /home/root/aia.txt");    
	exec("echo -n 2 > /home/root/dip4.txt");                                    
	exec("echo -n 1 > /home/root/update4.txt");  
	echo done;  
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=14'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=0'&'p3=0");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=8'&'p1=$para1'&'p2=$para2'&'p3=$para3'&'p4=$para4");
} 
//Code added by Jay End--------------
if($id == "DR1505RTU06") // GPCL Mahindra                                                                                                            
{                                                                                                                                         
	$para1=$para1/1000;                                                                                                                       
	$para2=$para2/1000;                                                                                                                       
	$para3=$para3/1000;                                                                                                                       
	$para4=$para4/1000;                                                                                                                       
																																			  
	$para1=round($para1,4);                                                                                                                   
	$para2=round($para2,4);                                                                                                                   
	$para3=round($para3,4);                                                                                                                   
	$para4=round($para4,4);                                                                                                                   
	shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6|' > /home/root/gpcl.txt");                                                             
	exec("echo -n 2 > /home/root/dip10.txt");                                                                                                  
	exec("echo -n 1 > /home/root/update10.txt");                                                                                               
	echo done;                                                                   
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=34'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	//("curl -m 10 http://124.123.122.157:85/rtu.php?id=10'&'p1=$para1'&'p2=$para2'&'p3=$para3'&'p4=$para4");
}         
///
if($id == "DR1505RTU08") // vijapura solar                             
{                                                                               
	$para1=$para1/1000;                                                             
	$para2=$para2/1000;                                                             
	$para3=$para3/1000;                                                             
	$para4=$para4/1000;                                                             
	$para5=$para7/10;
	$para6=$para8;                                                                         
	$para1=round($para1,4);                                                         
	$para2=round($para2,4);                                                         
	$para3=round($para3,4);                                                         
	$para4=round($para4,4);                                                         

	shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6' > /home/root/vijapura.txt");
	exec("echo -n 2 > /home/root/dip11.txt");                                       
	exec("echo -n 1 > /home/root/update11.txt");                                    
	echo done;                                                                      
	shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=42'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
	//shell_exec("curl -m 10 http://124.123.122.157:85/rtu.php?id=9'&'p1=$para1'&'p2=$para2'&'p3=$para3'&'p4=$para4");
}
//if($id == "DR1503026") // ZODIAc solar                                                                           
//{                                                                                                                    
//$para1=$para1/1000;                                                                                                  
//$para2=$para2/1000;                                                                                                  
//$para3=$para3/1000;                                                                                                  
//$para4=$para4/1000;                                                                                                  
//$para5=$para7;                                                                                                    
//$para6=$para8;                                                                                                       
                                                                                                                     
//shell_exec("echo -n '$para1|$para2|$para3|$para4|$para5|$para6' > /home/root/zodiac.txt");
//exec("echo -n 2 > /home/root/dip12.txt");                                                                            
//exec("echo -n 1 > /home/root/update12.txt");                                                                         
//echo done;                                                                                                           
//shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=47'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para3'&'p3=$para4");
//} 
}                                 
else
{
echo "not a posty data";
}
?>

