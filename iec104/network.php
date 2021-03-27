<?php
require_once 'controller/init.php';
require_once 'functions.php';

$str1 = "00142da2974f  IPv4 = [ Method=dhcp, Address=172.16.16.201, Netmask=255.255.255.0, Gateway=172.16.16.1 ]";
'$str2 = "  Nameservers = [ 8.8.8.8, 8.8.4.4, 4.2.2.2 ]";
// $ethernet0 = $details["ethernet0"];
// $ethernet1 = $details["ethernet1"];

/* Network Summary Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCall'])) {

    // //if ajax call to get configuration
    if ($_POST['ajaxCall'] === "getNetworkSummary") {

        $ipv4Details = getIPv4Details();

        if ($ipv4Details == "fail" || empty($ipv4Details)) {
            $result = "fail";
        } else {
            //if ip settings are received successfully
            $dnsDetails = getDNSDetails();

            if ($dnsDetails != "fail" && !empty($dnsDetails)) {
                $ipv4Details["dns"] = $dnsDetails;
            }
            $result = json_encode($ipv4Details);
        }

    }

    if ($_POST['ajaxCall'] === "getRoutingTable") {

        $data = getRoutingTable();

        if (empty($data)) {
            $result = "fail";
        } else {
            $result = $data;
        }

    }

    //if ajax call to update network configuration
    if (strtolower($_POST['ajaxCall']) === "edit") // you can write the variable name same as input name idas input in form element.
    {

        $result = updateNetworkSummary(); //updates network configuration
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
			<div class="col-md-6">
				<div class="alert alert-warning alert-dismissible">
					<h4><i class="icon fa fa-warning"></i> Warning!</h4>
					Changes to these settings may result in loss of connectivity with the device.
				</div>
			</div>
		</div>
		<div class="row">
			<div class="col-md-6">

				<form id="ethernet0Form" method="post">
					<!-------IP Configuration------->
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">Ethernet 1 Configuration Settings</h3>
							</div>
							<div class="box-body table-responsive">
								<div class="col-md-12">
									<input type="hidden" name="ethernetName" id="ethernetName" value="" />
									<input type="radio" name="status" id="dhcp" value="dhcp" style="cursor:pointer" />
									<b>Automatic IP (DHCP)</b>&nbsp;&nbsp;
									<input type="radio" name="status" id="static" value="static"
										style="cursor:pointer" />
									<b>Manual IP</b>
									<table id="example1" class="table table-bordered table-striped" width="100%">
										<tr>
											<th>IP Address:</th>
											<td><input type="text" name="ipaddress" id="ipaddress"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo $ipv4Details['Address']; ?>" required><span
													id="err1" style="color:red;"></span></td>
										</tr>
										<tr>
											<th>IP Subnet Mask:</th>
											<td>
												<select name="ipsubnetmask" id="ipsubnetmask" style="cursor:pointer"
													required>
													<option value="">Select</option>
													<option value="255.0.0.0">255.0.0.0</option>
													<option value="255.128.0.0">255.128.0.0</option>
													<option value="255.192.0.0">255.192.0.0</option>
													<option value="255.224.0.0">255.224.0.0</option>
													<option value="255.240.0.0">255.240.0.0</option>
													<option value="255.248.0.0">255.248.0.0</option>
													<option value="255.252.0.0">255.252.0.0</option>
													<option value="255.254.0.0">255.254.0.0</option>
													<option value="255.255.0.0">255.255.0.0</option>
													<option value="255.255.128.0">255.255.128.0</option>
													<option value="255.255.192.0">255.255.192.0</option>
													<option value="255.255.224.0">255.255.224.0</option>
													<option value="255.255.240.0">255.255.240.0</option>
													<option value="255.255.248.0">255.255.248.0</option>
													<option value="255.255.252.0">255.255.252.0</option>
													<option value="255.255.254.0">255.255.254.0</option>
													<option value="255.255.255.0">255.255.255.0</option>
													<option value="255.255.255.128">255.255.255.128</option>
													<option value="255.255.255.192">255.255.255.192</option>
													<option value="255.255.255.224">255.255.255.224</option>
													<option value="255.255.255.240">255.255.255.240</option>
													<option value="255.255.255.248">255.255.255.248</option>
													<option value="255.255.255.252">255.255.255.252</option>
												</select>
											</td>
										</tr>
										<tr>
											<th>Default Gateway:</th>
											<td><input type="text" name="defaultgateway" id="defaultgateway"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo $ipv4Details['Gateway']; ?>" required></td>
										</tr>
									</table>
								</div>
								<!-------!.IP Configuration------->

								<!--------DNS Configuration------->
								<div class="col-md-12">


									<table id="example1" class="table table-bordered table-striped" width="100%">
										<tr>
											<th>Preferred DNS Address:</th>
											<td><input type="text" name="prednsaddress" id="prednsaddress"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo trim($dnsDetails[0]); ?>" required><span id="err4"
													style="color:red;"></span></td>
										</tr>
										<tr>
											<th>Alternate DNS Address:</th>
											<td><input type="text" name="altdnsaddress" id="altdnsaddress"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo trim($dnsDetails[1]); ?>" required><span id="err5"
													style="color:red;"></span></td>
										</tr>
									</table>
								</div>
								<!-------!.DNS Configuration------->

								<div class="col-md-12">
									<div class="col-md-3">
										<center>
											<button class="btn btn-block btn-success btn-lg"
												type="Submit">Apply</button>&nbsp;
										</center>
									</div>
									<div class="col-md-3">
										<center>
											<button class="btn btn-block btn-success btn-lg"
												onClick="cancelFun();">Cancel</button>&nbsp;
										</center>
									</div>
								</div>
							</div>
						</div>
					</div>
				</form>

			</div>

			<div class="col-md-6">

				<form id="ethernet1Form" method="post">
					<!-------IP Configuration------->
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">Ethernet 2 Configuration Settings</h3>
							</div>
							<div class="box-body table-responsive">
								<div class="col-md-12">

									<input type="hidden" name="ethernetName" id="ethernetName" value="" />
									<input type="radio" name="status" id="dhcp" value="dhcp" style="cursor:pointer" />
									<b>Automatic IP (DHCP)</b>&nbsp;&nbsp;
									<input type="radio" name="status" id="static" value="static"
										style="cursor:pointer" />
									<b>Manual IP</b>
									<table id="example1" class="table table-bordered table-striped" width="100%">
										<tr>
											<th>IP Address:</th>
											<td><input type="text" name="ipaddress" id="ipaddress"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo $ipv4Details['Address']; ?>" required><span
													id="err1" style="color:red;"></span></td>
										</tr>
										<tr>
											<th>IP Subnet Mask:</th>
											<td>
												<select name="ipsubnetmask" id="ipsubnetmask" style="cursor:pointer"
													required>
													<option value="">Select</option>
													<option value="255.0.0.0">255.0.0.0</option>
													<option value="255.128.0.0">255.128.0.0</option>
													<option value="255.192.0.0">255.192.0.0</option>
													<option value="255.224.0.0">255.224.0.0</option>
													<option value="255.240.0.0">255.240.0.0</option>
													<option value="255.248.0.0">255.248.0.0</option>
													<option value="255.252.0.0">255.252.0.0</option>
													<option value="255.254.0.0">255.254.0.0</option>
													<option value="255.255.0.0">255.255.0.0</option>
													<option value="255.255.128.0">255.255.128.0</option>
													<option value="255.255.192.0">255.255.192.0</option>
													<option value="255.255.224.0">255.255.224.0</option>
													<option value="255.255.240.0">255.255.240.0</option>
													<option value="255.255.248.0">255.255.248.0</option>
													<option value="255.255.252.0">255.255.252.0</option>
													<option value="255.255.254.0">255.255.254.0</option>
													<option value="255.255.255.0">255.255.255.0</option>
													<option value="255.255.255.128">255.255.255.128</option>
													<option value="255.255.255.192">255.255.255.192</option>
													<option value="255.255.255.224">255.255.255.224</option>
													<option value="255.255.255.240">255.255.255.240</option>
													<option value="255.255.255.248">255.255.255.248</option>
													<option value="255.255.255.252">255.255.255.252</option>
												</select>
											</td>
										</tr>
										<tr>
											<th>Default Gateway:</th>
											<td><input type="text" name="defaultgateway" id="defaultgateway"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo $ipv4Details['Gateway']; ?>" required></td>
										</tr>
									</table>
								</div>
								<!-------!.IP Configuration------->

								<!--------DNS Configuration------->
								<div class="col-md-12">


									<table id="example1" class="table table-bordered table-striped" width="100%">
										<tr>
											<th>Preferred DNS Address:</th>
											<td><input type="text" name="prednsaddress" id="prednsaddress"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo trim($dnsDetails[0]); ?>" required><span id="err4"
													style="color:red;"></span></td>
										</tr>
										<tr>
											<th>Alternate DNS Address:</th>
											<td><input type="text" name="altdnsaddress" id="altdnsaddress"
													pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4"
													value="<?php echo trim($dnsDetails[1]); ?>" required><span id="err5"
													style="color:red;"></span></td>
										</tr>
									</table>
								</div>
								<!-------!.DNS Configuration------->

								<div class="col-md-12">
									<div class="col-md-3">
										<center>
											<button class="btn btn-block btn-success btn-lg"
												type="Submit">Apply</button>&nbsp;
										</center>
									</div>
									<div class="col-md-3">
										<center>
											<button class="btn btn-block btn-success btn-lg"
												onClick="cancelFun();">Cancel</button>&nbsp;
										</center>
									</div>
								</div>
							</div>
						</div>
					</div>
				</form>
			</div>
		</div>
		<div class="row">
		<div class="col-md-3"></div>
		<div class="col-md-6">

				<form id="ethernet1Form" method="post">
					<!-------IP Configuration------->
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">Routing Table</h3>
							</div>
							<div class="box-body table-responsive">
								<pre id="routingTableData"></pre>
							</div>
						</div>
					</div>
				</form>
			</div>
		</div>

</div>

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
	ipv4Method = "<?php echo $ipv4Details['Method']; ?>";
	subnetmask = "<?php echo trim($ipv4Details['Netmask']); ?>";
	ipv4Method.trim().toLowerCase() === "dhcp" ? $('input[name=ip][value=dhcp]').prop('checked', true) : $(
		'input[name=ip][value=static]').prop('checked', true);
	$('#ipsubnetmask').val(subnetmask);
</script>
<script src="assets/js/network.js"></script>




</html>