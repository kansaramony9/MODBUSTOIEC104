<?php
require_once 'controller/init.php';
require_once 'controller/iecConfigController.php';

$iecConfigController = new IECConfigController();

$configDetails = $iecConfigController->getConfigurationDetails();

/* IEC Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCall'])) {
	// //if ajax call to get configuration
	//     if ($_POST['ajaxCall'] === "getIECConfig") // you can write the variable name same as input name idas input in  form element.
	//     {

	//         $result = json_encode($iecConfigController->getConfigurationDetails()); //updates configuration

	//     }
	//if ajax call to update configuration
	if (strtolower($_POST['ajaxCall']) === "edit") // you can write the variable name same as input name idas input in  form element.
	{

		$result = $iecConfigController->updateConfigurationDetails(); //updates configuration
		// if ($status === "success") {
		// //	$result = json_encode($iecConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
		// } else {
		// 	$result = $status;
		// }
	}

	$_POST = array();

	echo $result;

	exit(); //returns the response to the ajax

}
?>
<!-- Header -->
<?php include "layout/header.php"; ?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">


		<!-- Main content -->
		<section class="content">
			<form id="updateChannelForm" enctype="multipart/form-data" method="post">
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">IEC 104 Configration </h3>

								<div class="box-tools pull-right">

								</div>
							</div>
						</div>
					</div>
				</div>
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">RTU Port No. </h3>
								<div class="box-tools pull-right">

								</div>
							</div>
							<div class="box-body with-border">
								<div class="col-md-5">
									<table class="table table-bordered table-striped table-striped">
										<th>Port No.</th>
										<td><input type="text" name="port" id="port" value="<?php echo $configDetails['port']; ?>" required></td>
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>
				<div class="row">
					<div class="col-md-3">
						<div class="alert alert-info alert-dismissible">

							<h4><i class="icon fa fa-info"></i> Maximum 4 clients are allowed !</h4>

						</div>
					</div>
				</div>
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">Client/Master Configuration </h3>
								<div class="box-tools pull-right">

								</div>
							</div>
							<div class="box-body with-border">
								<div class="col-md-6">

									<table class="table table-bordered table-striped">
										<tr>
											<th>Client IP Address 1 (Primary)
												:
												</td>
											<td><input type="text" name="ip1" id="ip1" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip1']; ?>" required>

											</td>
										</tr>

										<tr>
											<th>Client IP Address 2 :</td>
											<td><input type="text" name="ip2" id="ip2" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip2']; ?>" required></td>
										</tr>
									</table>
								</div>
								<div class="col-md-6">

									<table class="table table-bordered table-striped">
										<tr>
											<th>Client IP Address 3 :</td>
											<td><input type="text" name="ip3" id="ip3" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip3']; ?>" required></td>
										</tr>

										<tr>
											<th>Client IP Address 4 :</th>
											<td><input type="text" name="ip4" id="ip4" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip4']; ?>" required></td>
										</tr>
									</table>
								</div>

							</div>
						</div>
					</div>

				</div>

				<div class="row">
					<div class="col-md-12">
						<div class="box">
								<div class="box-header with-border">
								<h3 class="box-title">Timeout Configuration </h3>
								<div class="box-tools pull-right">

								</div>
							</div>
							<div class="box-body with-border">
								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										<tr>
											<th>T0 (in seconds):</th>
											<td><input type="number" name="t0" id="t0" value="<?php echo $configDetails['t0']; ?>" class="slider form-control" required></td>
										</tr>
										<tr>
											<th>T2 (in seconds):</th>
											<td><input type="number" name="t2" id="t2" value="<?php echo $configDetails['t2']; ?>" class="slider form-control" required></td>
										</tr>
										
									</table>
								</div>
								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										<tr>
											<th>T1 (in seconds):</th>
											<td><input type="number" name="t1" id="t1" value="<?php echo $configDetails['t1']; ?>" class="slider form-control" required></td>
										</tr>
										<tr>
											<th>T3 (in seconds):</th>
											<td><input type="number" name="t3" id="t3" value="<?php echo $configDetails['t3']; ?>" class="slider form-control" required></td>
										</tr>
										
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">Configuration </h3>
								<div class="box-tools pull-right">

								</div>
							</div>
							<div class="box-body with-border">
								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										
										<tr>
											<th>K (No. of APDUs/frames):</th>
											<td><input type="number" min="1" max="32767" name="k" id="k" value="<?php echo $configDetails['k']; ?>" class="slider form-control" required>
											</td>
										</tr>
										
										<tr>
											<th>W (No. of APDUs/frames):</th>
											<td><input type="number" min="1" max="32767" name="w" id="w" value="<?php echo $configDetails['w']; ?>" class="slider form-control" required>
											</td>
										</tr>

										<tr>
											<th>APDU Data size (No. of octets):</th>
											<td><input type="number"  min="1" max="255" name="apdu_data_size" id="apdu_data_size" value="<?php echo $configDetails['apdu_data_size']; ?>" class="slider form-control" required readonly>
											</td>
										</tr>
									</table>
								</div>
								
								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										
										<tr>
											<th>Common ASDU size (No. of octets):</th>
											<td><input type="number" min="1" max="2" name="common_asdu_size" id="common_asdu_size" value="<?php echo $configDetails['common_asdu_size']; ?>" class="slider form-control" required>
											</td>
										</tr>

										<tr>
											<th>Cause of Transmission (No. of octets):</th>
											<td><input type="number"  min="1" max="2" name="cot_size" id="cot_size" value="<?php echo $configDetails['cot_size']; ?>" class="slider form-control" required>
											</td>
										</tr>

											
										<tr>
											<th>Information Object Address Size (No. of octets):</th>
											<td><input type="number"  min="1" max="3" name="ioa_size" id="ioa_size" value="<?php echo $configDetails['ioa_size']; ?>" class="slider form-control" required>
											</td>
										</tr>
									</table>
								</div>
								
							</div>
						</div>
					</div>
				</div>
				<div class="row">
					<div class="col-md-6">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">Periodic / Cyclic Configuration </h3>
								<div class="box-tools pull-right">

								</div>
							</div>
							<div class="box-body with-border">
								<div class="col-md-12">
									<table class="table table-bordered table-striped">
										<!-- Common address of the ASDU is implemented in Protocol Configuration page as it is added individually for each IEC104 mappings -->
										<!-- <tr> 
											
											<th>ASDU Address:</th>
											<td><input type="text" name="asdu" id="asdu" value="<?php echo $configDetails['asdu']; ?>" class="slider form-control" required></td>
										</tr> -->
										<tr>
											<th>Enable:</th>
											<td><select class="form-control select2" id="penable" name="penable">
													<option value="0">True</option>
													<option value="1">False</option>
												</select> </td>
										</tr>
										<tr>
											<th>Interval (in seconds):</th>
											<td><input type="number" name="p1" id="p1" value="<?php echo $configDetails['p1']; ?>" class="slider form-control" required></td>
										</tr>

										<!-- <tr>
											<th>Connection Timeout(in milliseconds):</th>
											<td><input type="number" name="ctime" id="ctime" value="<?php echo $configDetails['ctime']; ?>" class="slider form-control" readonly></td>
										</tr> -->
									</table>
								</div>
								
							</div>
						</div>
					</div>
				
					<div class="col-md-6">
						<div class="box">
							<div class="box-header with-border">
								<h3 class="box-title">Background Scan Configuration </h3>
								<div class="box-tools pull-right">

								</div>
							</div>
							<div class="box-body with-border">
								
								<div class="col-md-12">
									<table class="table table-bordered table-striped">

										
										<tr>
											<th>Enable:</th>
											<td><select class="form-control select2" id="bgscan_enable" name="bgscan_enable">
													<option value="0">True</option>
													<option value="1">False</option>
												</select> </td>
										</tr>
										<tr>
											<th>Interval(in seconds):</th>
											<td><input type="number" name="p2" id="p2" value="<?php echo $configDetails['p2']; ?>" class="slider form-control" required></td>
										</tr>

										<!-- <tr>
											<th>Select before Execute Timeout(in milliseconds):</th>
											<td><input type="number" name="select_timeout" id="select_timeout" min="0" value="<?php echo $configDetails['select_timeout']; ?>" class="slider form-control" required></td>
										</tr> -->
										
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>

				<div class="row">
					<div class="col-md-6">
						<div class="box">
							<div class="box-body with-border">
								<div class="col-md-12">
									<table class="table table-bordered table-striped">
										
										<tr>
											<th>Connection Timeout(in milliseconds):</th>
											<td><input type="number" name="ctime" id="ctime" value="<?php echo $configDetails['ctime']; ?>" class="slider form-control" readonly></td>
										</tr>
									</table>
								</div>
								
							</div>
						</div>
					</div>
				
				
				</div>
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-body with-border">

								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										<tr>
											<th>Intermediate State Suppression Time (in milliseconds):</th>
											<td><input type="text" name="stime" id="stime" value="<?php echo $configDetails['stime']; ?>" class="slider form-control" readonly></td>
										</tr>
										<tr>
											<th>Select /Execute Time Out (in milliseconds):</th>
											<td><input type="number" min="0" name="select_timeout" id="select_timeout" value="<?php echo $configDetails['select_timeout']; ?>" class="slider form-control" ></td>
										</tr>
										<tr>
											<th>Default Command Type:</th>
											<td><select class="form-control select2" name="ctype" id="ctype" >
													<option value="0">Persisted</option>
													<option value="1">Short Duration Pulse</option>
													<option value="2">Long Duration Pulse</option>
												</select></td>
										</tr>
									</table>
								</div>
							</div>
						</div>
					</div>
				</div>
				<center><button class="btn  btn-success btn-lg" style="width: 7%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>
			</form>
		</section>
		<!-- /.content -->
</div>
<!-- /.content-wrapper -->

<!-- Modals -->

<?php include 'layout/footer.php'; ?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/iecConfig.js"></script>
<script>
	$('#ctype').val("<?php echo $configDetails['ctype']; ?>");
	$('#penable').val("<?php echo $configDetails['penable']; ?>");
	$('#bgscan_enable').val("<?php echo $configDetails['bgscan_enable']; ?>");

</script>