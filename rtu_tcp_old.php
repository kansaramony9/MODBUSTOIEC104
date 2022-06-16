<?php

//check if request method is POST
if ($_SERVER["REQUEST_METHOD"] == "POST") {
	//Receive Jason Data
	$content = trim(file_get_contents("php://input"));

	//Attempt to decode the incoming RAW post data from JSON.
	$d = json_decode($content, true);

	//If json_decode failed, the JSON is invalid.
	if (!is_array($d)) {
		$error = "Receivd invalid Json error";
		//file_put_contents("log/pds.txt",date("Y/m/d h:i:sa") . $error ."\r\n",FILE_APPEND);
		throw new Exception('Received content contained invalid JSON!');
	}
	$id = $d["deviceid"];
	$para1 = $d["p0"];
	$para2 = $d["p1"];
	$para3 = $d["p2"];
	$para4 = $d["p3"];
	$para5 = $d["p4"];
	$para6 = $d["p5"];
	echo $id;
	if ($id == "DR00016") // Chandarava                                      
	{
		//$para1=$para1/1000;                                                             
		//$para2=$para2/1000;                                                       
		//$para3=$para3/1000;                                                             
		//$para4=$para4/1000;                                                             

		$para1 = round($para1, 4);
		$para2 = round($para2, 4);
		shell_exec("echo -n '$para1|$para2|$para3|$para4' > /home/root/chandarva.txt");
		#exec("echo -n 1 > /home/root/dip16.txt");                                       
		#exec("echo -n 1 > /home/root/update16.txt");                                    
		echo "done";
		#shell_exec("curl -m 10 http://139.162.57.9/rtu/dataupload/rtudata.php?ssid=30'&'rtuid=1'&'p0=$para1'&'p1=$para2'&'p2=$para4'&'p3=$para3");
	}
} else {
	echo "Not a POST Data";
}
