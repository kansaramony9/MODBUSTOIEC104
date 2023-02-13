<?php

define("ETH_1_CONFIG_PATH", "/etc//eth0.yaml");
define("ETH_2_CONFIG_PATH", "/var/www/html/iec104/eth1.yaml");
define("ETH_1_NAME", "eth0");
define("ETH_2_NAME", "eth1");

function isDHCPEnabled($ethernetName){
    $res = trim(shell_exec("netplan get ethernets.$ethernetName.dhcp4"));
    // $res = trim(shell_exec("cat $configPath | grep 'dhcp4: yes' | cut -d ':' -f2"));
    if(strpos($res,'true') !== false){
        return true;
    }
    return false;
}

function getIPAddress($ethernetName){
    $out1 = trim(shell_exec("ifconfig $ethernetName | grep 'inet ' | tr -s ' ' | cut -d ' ' -f3"));
    if(empty($out1)){
        return "";
    }
    return $out1;
}

function getSubnetMask($ethernetName){
    $out1 = trim(shell_exec("ifconfig $ethernetName | grep 'inet ' | tr -s ' ' | cut -d ' ' -f5"));
    if(empty($out1)){
        return "";
    }
    return $out1;
}

function getGateway($ethernetName){
    $out1 = trim(shell_exec("ip route show | grep default | grep $ethernetName |  head -n 1 | cut -d ' ' -f3"));
    if(empty($out1)){
        return "";
    }
    return $out1;
}

function getNameServers($ethernetName){
    $nameServers = [];

    $out1 = trim(shell_exec("resolvectl --interface=$ethernetName dns | cut -d ':' -f2"));

    if(empty($out1))
    {
        return [];
    }

    $nameServerList = preg_split('/\s+/', $out1);
    $nameServers[] = $nameServerList[0];

    if(count($nameServerList) > 1){
        $nameServers[] = $nameServerList[1];
    }
    return $nameServers;

}


function getIPv4Details($ethernetName){
    $keyValPair = array();

    $ipAddress = getIPAddress($ethernetName);
    $gateway = getGateway($ethernetName);
    $netmask = getSubnetMask($ethernetName);
    $ipMethod = isDHCPEnabled($ethernetName) ? "dhcp" : "manual";
    $dnsDetails = getNameServers($ethernetName);

    $keyValPair['Address'] = $ipAddress;
    $keyValPair['Gateway'] = $gateway;
    $keyValPair['Method'] = $ipMethod;
    $keyValPair['Netmask'] = $netmask;
    $keyValPair['DNS'] = $dnsDetails;
    return $keyValPair;
}

function updateEthernetDetails($ethernetName){
    $ipMethod = $_POST['ip'];
    $alternetEthernetName = $ethernetName === ETH_1_NAME ? ETH_2_NAME : ETH_1_NAME;
    $ipsubnetmask = strtolower($ipMethod) !== "dhcp" ? ltrim($_POST['ipsubnetmask'],"/") : "";
    $ipaddress = strtolower($ipMethod) !== "dhcp" ? "[".$_POST['ipaddress']."/".$ipsubnetmask."]" : "";
    $defaultgateway = strtolower($ipMethod) !== "dhcp" ? $_POST['defaultgateway'] : "";
    $dns1 = strtolower($ipMethod) !== "dhcp" ? $_POST['prednsaddress'] : "";
    $dns2 = strtolower($ipMethod) !== "dhcp" ? $_POST['altdnsaddress'] : "";
    $nameServers = strtolower($ipMethod) !== "dhcp" ? "[$dns1,$dns2]" : "";
    $dhcp = "no";


    if(strtolower($ipMethod) === "dhcp"){
        $dhcp = "yes";
    }

    //echo "\n dhcp: $dhcp , alternet eth name : $alternetEthernetName, subnet : $ipsubnetmask , ipaddress : $ipaddress , gateway : $defaultgateway , dns : [$nameServers]"."\n";

   
    
    trim(shell_exec("netplan set ethernets.$ethernetName.dhcp4='$dhcp'"));

    if(strtolower($ipMethod) !== "dhcp" && empty(getGateway($alternetEthernetName))){
        //echo "\nUpdating gateway for ethernet $ethernetName <netplan set ethernets.$ethernetName.gateway4='$defaultgateway'>  \n";
           
        trim(shell_exec("/usr/sbin/netplan set ethernets.$ethernetName.gateway4='$defaultgateway'"));
    
    
    }

    trim(shell_exec("/usr/sbin/netplan set ethernets.$ethernetName.addresses='$ipaddress'"));
    trim(shell_exec("/usr/sbin/netplan set ethernets.$ethernetName.nameservers.addresses=$nameServers"));
    trim(shell_exec("/usr/sbin/netplan set ethernets.$ethernetName.nameservers.addresses=$nameServers"));
    
    $appliedOut = shell_exec("/usr/sbin/netplan apply");

    if(!empty($appliedOut)){
        return "fail";
    }
    return "success";
}

/* Ethernet 1  */

function getEth1IPAddress(){
    $res = trim(shell_exec("ifconfig eth0 | grep 'inet ' | tr -s ' ' | cut -d ' ' -f3"));
    if(!empty($res)){
        return $res;
    }
    return false;
}

function getEth1Details(){
    return getIPv4Details(ETH_1_NAME);
}

function updateEth1Details(){
    return updateEthernetDetails(ETH_1_NAME);
}

/* Ethernet 1 Section Ends */

/* Ethernet 2  */
function getEth2IPAddress(){
    $res = trim(shell_exec("ifconfig eth1 | grep 'inet ' | tr -s ' ' | cut -d ' ' -f3"));

    if(!empty($res)){
        return $res;
    }
    return false;
}

function getEth2Details(){
    return getIPv4Details(ETH_2_NAME);
}

function updateEth2Details(){
    return updateEthernetDetails(ETH_2_NAME);
}

function getIPv4Details2($configPath){
    $keyValPair = array();

    $ipAddress = "";
    $gateway = "";
    $netmask = "";
    $ipMethod = "dhcp";
    $dnsDetails = [];

    // echo $configPath."\n";
	
 


    if(!isDHCPEnabled($configPath))
    {
        $ipMethod = "manual";
        
	$myfile = fopen($configPath, "r") or die("Unable to open file!");
	$contents = fread($myfile,filesize($configPath));
	//print_r(explode(PHP_EOL,$contents));
        $lines = explode("\n",$contents);
	//print_r($lines);
	//echo "\n";
        for ($i=0; $i < sizeof($lines) ; $i++) { 
            $line = $lines[$i];
	    //echo $i.":".$line."\n";

            if(strpos($line,'addresses') !== false){
		
                $i++;

                $data1 = explode("/",explode("-",$lines[$i])[1]);
		
		
                $ipAddress = trim($data1[0]);
                $netmask = "/".trim($data1[1]);
		        //echo $ipAddress.$netmask."\n";
                continue;
            }

            if(strpos($line,'gateway4') !== false){
                

                $data1 = explode(":",$lines[$i]);

                $gateway = trim($data1[1]);
		//echo "Gateway : ".$gateway."\n"        ;
                continue;
            }

            if(strpos($line,'nameservers') !== false){
                $i++;
		
		//echo rtrim(ltrim(trim(explode(":",$lines[$i])[1]),"["),"]")." jjj\n";
                $data1 = explode(",",rtrim(ltrim(trim(explode(":",$lines[$i])[1]),"["),"]"));

                $dnsDetails[] = trim($data1[0]);
                $dnsDetails[] = trim($data1[1]);
		//print_r($dnsDetails);
                continue;
            }


        }
	    fclose($myfile);
    }

    $keyValPair['Address'] = $ipAddress;
    $keyValPair['Gateway'] = $gateway;
    $keyValPair['Method'] = $ipMethod;
    $keyValPair['Netmask'] = $netmask;
    $keyValPair['DNS'] = $dnsDetails;
    return $keyValPair;
}


/* Ethernet 2 Section Ends */

function getRouteTable(){
    $out = shell_exec("route -n | tail -n +2");
    $out = trim($out);
    return $out;
    return ltrim(shell_exec("route -n | tail -n +2")," ");
}

function getIPv4Details1()
{
    $ip = shell_exec("connmanctl services  |  cut -d '_' -f2 | tr -d '\n'");

    $a = "connmanctl services ethernet_";
    $b = $ip;
    $c = "_cable | grep \"IPv4 =\"";

    $ipv4Command = $a . $b . $c;
    //echo $d;
    $ipall = shell_exec($ipv4Command);
    $keyValPair = array();

    $temp = explode(", ", preg_replace('/\]/i', "", explode('[', $ipall)[1]));
    foreach ($temp as $val) {
        $keyValueArr = explode("=", $val);
        $keyValPair[trim($keyValueArr[0])] = $keyValueArr[1];
    }
    return $keyValPair;
}

function getDNSDetails()
{
    $ip = shell_exec("connmanctl services  |  cut -d '_' -f2 | tr -d '\n'");
    $a1 = "connmanctl services ethernet_";
    $b1 = $ip;
    $c1 = "_cable | grep \"Nameservers =\"";
    $dnsConfigCommand = $a1 . $b1 . $c1;
    $ipnameserver = shell_exec($dnsConfigCommand);
    // print_r(preg_replace('\/= [/i', " ", explode('IPv4', $ipnameserver)[1]));
    $temp = explode(", ", preg_replace('/\]/i', "", explode('[', $ipnameserver)[1]));
    return $temp;
}
//*Note:- Uncomment all shell_exec when testing on actual device

function updateNetworkSummary()
{

    $result = "success";
    $ipMethod = $_POST['ip'];

    $out_ip = shell_exec("connmanctl services  |  cut -d '_' -f2 | tr -d '\n'");

    $a = "connmanctl config ethernet_";
    $b = $out_ip;

    //manual ip
    $c = "_cable --ipv4 manual ";

    // dhcp
    $f = "_cable --ipv4 dhcp";

    // nameserver dns
    $e = "_cable --nameservers ";
    if (strtolower($ipMethod) === "dhcp") {

        //dhcp ip string
        $updateIPv4Command = $a . $b . $f;

        $out = shell_exec($updateIPv4Command);
        if (!empty($out)) {
            $result = "fail";
        }
    } else {
        $ipaddress = $_POST['ipaddress'];
        $ipsubnetmask = $_POST['ipsubnetmask'];
        $defaultgateway = $_POST['defaultgateway'];
        $dns1 = $_POST['prednsaddress'];
        $dns2 = $_POST['altdnsaddress'];

        //dns nameserver
        $dnsUpdateCommand = $a . $b . $e . $dns1 . " " . $dns2;
        //manualIP command string

        $updateIPv4Command = $a . $b . $c . $ipaddress . " " . $ipsubnetmask . " " . $defaultgateway;

        $out1 = shell_exec($updateIPv4Command);

        $out2 = shell_exec($dnsUpdateCommand);
        if (!empty($out1) && !empty($out2)) {
            $result = "fail";
        }
    }
    return $result;
}
