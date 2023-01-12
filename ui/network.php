<?php
require_once 'controller/init.php';
require_once 'controller/networkController.php';

$str1 = "00142da2974f  IPv4 = [ Method=dhcp, Address=172.16.16.201, Netmask=255.255.255.0, Gateway=172.16.16.1 ]";
$str2 = "  Nameservers = [ 8.8.8.8, 8.8.4.4, 4.2.2.2 ]";

// $ipv4Details = getIPv4Details($str1);
// $dnsDetails = getDNSDetails($str2);
$eth1IPv4Details = getEth1Details();
$eth2IPv4Details = getEth2Details();
$routeResponse = getRouteTable();
// $modbusMasterConfigController = new ModbusMasterConfigController();

// // $configDetails = $modbusMasterConfigController->getConfigurationDetails();

/* Network Summary Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCall'])) {

    // //if ajax call to get configuration
    // if ($_POST['ajaxCall'] === "getNetworkSummary") {

    //     $str1 = "00142da2974f  IPv4 = [ Method=dhcp, Address=172.16.16.201, Netmask=255.255.255.0, Gateway=172.16.16.1 ]";
    //     $str2 = "  Nameservers = [ 8.8.8.8, 8.8.4.4, 4.2.2.2 ]";

    //     $ipv4Details = getIPv4Details($str1);
    //     $dnsDetails = getDNSDetails($str2);

    //     $result = json_encode(array("ipv4" => $ipv4Details, "dns" => $dnsDetails));
    // }

    //if ajax call to update network configuration
    if (strtolower($_POST['ajaxCall']) === "edit") // you can write the variable name same as input name idas input in form element.
    {
		if(intval($_POST['eth_no']) == 1){
			$result = updateEth1Details();
		}else{
			$result = updateEth2Details();
		}
        // if ($status === "success") {
        //     $result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
        // } else {
        //     $result = $status;
        // }
    }

    $_POST = array();

    echo $result;

    exit(); //returns the response to the ajax

}

?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php";?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">
		<div class="row">
			<div class="col-md-12">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">IPv4 Configuration</h3>
					</div>
				</div>
			</div>
		</div>
		<div class="row">
			<!-------Ethernet 1 IP Configuration------->
			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Ethernet 2 IP Configuration Settings</h3>
					</div>
					<div class="box-body table-responsive">
						<form id="eth1Form" method="post">
							<div class="col-md-12">
								<p><b>Warning: Changes to these settings may result in loss of connectivity with the
									device.</b></p>
									<input type="radio" name="ip" id="ip1" value="dhcp" style="cursor:pointer" />
									<b>Automatic IP (DHCP)</b>&nbsp;&nbsp;
									<input type="radio" name="ip" id="ip2" value="manual" style="cursor:pointer" />
									<b>Manual IP</b>

								<table id="example1" class="table table-bordered table-striped" width="100%">
									<!-------IP Configuration------->
									<input type="hidden" name="eth_no" value = "1">
									<tr>
										<th>IP Address:</th>
										<td><input type="text" name="ipaddress" id="ipaddress"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $eth1IPv4Details['Address']; ?>" required><span id="err1"
												style="color:red;"></span></td>
									</tr>
									<tr>
										<th>IP Subnet Mask:</th>
										<td>
											<select name="ipsubnetmask" id="ipsubnetmask" style="cursor:pointer"
												required>
												<option value="">Select</option>
												<option value="/8">255.0.0.0</option>
												<option value="/9">255.128.0.0</option>
												<option value="/10">255.192.0.0</option>
												<option value="/11">255.224.0.0</option>
												<option value="/12">255.240.0.0</option>
												<option value="/13">255.248.0.0</option>
												<option value="/14">255.252.0.0</option>
												<option value="/15">255.254.0.0</option>
												<option value="/16">255.255.0.0</option>
												<option value="/17">255.255.128.0</option>
												<option value="/18">255.255.192.0</option>
												<option value="/19">255.255.224.0</option>
												<option value="/20">255.255.240.0</option>
												<option value="/21">255.255.248.0</option>
												<option value="/22">255.255.252.0</option>
												<option value="/23">255.255.254.0</option>
												<option value="/24">255.255.255.0</option>
												<option value="/25">255.255.255.128</option>
												<option value="/26">255.255.255.192</option>
												<option value="/27">255.255.255.224</option>
												<option value="/28">255.255.255.240</option>
												<option value="/29">255.255.255.248</option>
												<option value="/30">255.255.255.252</option>
											</select>
										</td>
									</tr>
									<tr>
										<th>Default Gateway:</th>
										<td><input type="text" name="defaultgateway" id="defaultgateway"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $eth1IPv4Details['Gateway']; ?>" ></td>
									</tr>
									<!-------!.IP Configuration------->

									<!-------DNS Configuration------->
									<tr>
										<th>Preferred DNS Address:</th>
										<td><input type="text" name="prednsaddress" id="prednsaddress"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo count($eth1IPv4Details["DNS"]) == 2 ? $eth1IPv4Details["DNS"][0] : ""; ?>" required><span id="err4"
												style="color:red;"></span></td>
									</tr>
									<tr>
										<th>Alternate DNS Address:</th>
										<td><input type="text" name="altdnsaddress" id="altdnsaddress"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo count($eth1IPv4Details["DNS"]) == 2 ? $eth1IPv4Details["DNS"][1] : ""; ?>" required><span id="err5"
												style="color:red;"></span></td>
									</tr>
									<!-------!.DNS Configuration------->

									<tr>
										<td colspan="2">
										<center>
											<div class="col-md-6">
													
														<button class="btn btn-block btn-success btn-lg" type="Submit">Apply</button>&nbsp;
													<!-- </center> -->
												</div>
												<div class="col-md-6">
													<!-- <center> -->
														<button class="btn btn-block btn-success btn-lg"
														onClick="cancelFun();">Cancel</button>&nbsp;
												
											</div>
											</center>
										</td>
									</tr>
								</table>
							</div>
						</form>
					</div>
				</div>
			</div>
			<!-------Ethernet 1 IP Configuration Ends ------->

			<!-------Ethernet 2 IP Configuration------->
			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Ethernet 1 IP Configuration Settings</h3>
					</div>
					<div class="box-body table-responsive">
						<form id="eth2Form" method="post">
							<div class="col-md-12">
								<p><b>Warning: Changes to these settings may result in loss of connectivity with the
									device.</b></p>
									<input type="radio" name="ip" id="ip1" value="dhcp" style="cursor:pointer" />
									<b>Automatic IP (DHCP)</b>&nbsp;&nbsp;
									<input type="radio" name="ip" id="ip2" value="manual" style="cursor:pointer" />
									<b>Manual IP</b>

								<table id="example1" class="table table-bordered table-striped" width="100%">
									<!-------IP Configuration------->
									<input type="hidden" name="eth_no" value = "2">
									<tr>
										<th>IP Address:</th>
										<td><input type="text" name="ipaddress" id="ipaddress"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $eth2IPv4Details['Address']; ?>" required><span id="err1"
												style="color:red;"></span></td>
									</tr>
									<tr>
										<th>IP Subnet Mask:</th>
										<td>
											<select name="ipsubnetmask" id="ipsubnetmask" style="cursor:pointer"
												required>
												<option value="">Select</option>
												<option value="/8">255.0.0.0</option>
												<option value="/9">255.128.0.0</option>
												<option value="/10">255.192.0.0</option>
												<option value="/11">255.224.0.0</option>
												<option value="/12">255.240.0.0</option>
												<option value="/13">255.248.0.0</option>
												<option value="/14">255.252.0.0</option>
												<option value="/15">255.254.0.0</option>
												<option value="/16">255.255.0.0</option>
												<option value="/17">255.255.128.0</option>
												<option value="/18">255.255.192.0</option>
												<option value="/19">255.255.224.0</option>
												<option value="/20">255.255.240.0</option>
												<option value="/21">255.255.248.0</option>
												<option value="/22">255.255.252.0</option>
												<option value="/23">255.255.254.0</option>
												<option value="/24">255.255.255.0</option>
												<option value="/25">255.255.255.128</option>
												<option value="/26">255.255.255.192</option>
												<option value="/27">255.255.255.224</option>
												<option value="/28">255.255.255.240</option>
												<option value="/29">255.255.255.248</option>
												<option value="/30">255.255.255.252</option>
											</select>
										</td>
									</tr>
									<tr>
										<th>Default Gateway:</th>
										<td><input type="text" name="defaultgateway" id="defaultgateway"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo $eth2IPv4Details['Gateway']; ?>"></td>
									</tr>
									<!-------!.IP Configuration------->

									<!-------DNS Configuration------->
									<tr>
										<th>Preferred DNS Address:</th>
										<td><input type="text" name="prednsaddress" id="prednsaddress"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo count($eth2IPv4Details["DNS"]) == 2 ? $eth2IPv4Details["DNS"][0] : ""; ?>" required><span id="err4"
												style="color:red;"></span></td>
									</tr>
									<tr>
										<th>Alternate DNS Address:</th>
										<td><input type="text" name="altdnsaddress" id="altdnsaddress"
												pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
												value="<?php echo count($eth2IPv4Details["DNS"]) == 2 ? $eth2IPv4Details["DNS"][1] : ""; ?>" required><span id="err5"
												style="color:red;"></span></td>
									</tr>
									<!-------!.DNS Configuration------->

									<tr>
										<td colspan="2">
										<center>
											<div class="col-md-6">
													
														<button class="btn btn-block btn-success btn-lg" type="Submit">Apply</button>&nbsp;
													<!-- </center> -->
												</div>
												<div class="col-md-6">
													<!-- <center> -->
														<button class="btn btn-block btn-success btn-lg"
														onClick="cancelFun();">Cancel</button>&nbsp;
												
											</div>
											</center>
										</td>
									</tr>
								</table>
							</div>
						</form>
					</div>
				</div>
			</div>
			<!-------Ethernet 2 IP Configuration Ends ------->

			
		</div>
<!-------Route response row------->
			<div class="row">
				<div class="col-md-3"></div>
				<div class="col-md-6">
					<div class="box">
						<div class="box-header with-border">
							<h3 class="box-title">IP Routing Table</h3>
						</div>
						<div class="box-body" style="padding: 0;">
							<pre><?php echo $routeResponse; ?></pre>				
						</div>
					</div>
				</div>
			</div>
				<!-------Route response ends------->
	</section>
	<!-- /.content -->
</div>
<!-- /.content-wrapper -->
<!-- Modals -->

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>
<script>
	eth1ipv4Gateway =  "<?php echo $eth1IPv4Details['Gateway']; ?>";
	eth1ipv4Method = "<?php echo $eth1IPv4Details['Method']; ?>";
	 eth1subnetmask = "<?php echo trim($eth1IPv4Details['Netmask']); ?>";
	 eth1ipv4Method.trim().toLowerCase()==="dhcp" ? $('#eth1Form input[name=ip][value=dhcp]').prop('checked', true) : $('#eth1Form input[name=ip][value=manual]').prop('checked', true);
	 
	 //  $('#eth1Form #ipsubnetmask').val(eth1subnetmask);
	 /* Selecting subnet mask by subnet mask(E.g. '255.255.255.0') i.e. option text rather than bits (/24) i.e. option values. */
	 $(`#eth1Form #ipsubnetmask option:contains(${eth1subnetmask})`).attr('selected', 'selected');

	 eth2ipv4Gateway = "<?php echo $eth2IPv4Details['Gateway']; ?>";
	 eth2ipv4Method = "<?php echo $eth2IPv4Details['Method']; ?>";
	 eth2subnetmask = "<?php echo trim($eth2IPv4Details['Netmask']); ?>";
	 eth2ipv4Method.trim().toLowerCase()==="dhcp" ? $('#eth2Form input[name=ip][value=dhcp]').prop('checked', true) : $('#eth2Form input[name=ip][value=manual]').prop('checked', true);

	 
	 

	 //  $('#eth2Form #ipsubnetmask').val(eth2subnetmask);
	 /* Selecting subnet mask by subnet mask(E.g. '255.255.255.0') i.e. option text rather than bits (/24) i.e. option values. */
	 $(`#eth2Form #ipsubnetmask option:contains(${eth1subnetmask})`).attr('selected', 'selected');


</script>
<script src="assets/js/network.js"></script>




</html>