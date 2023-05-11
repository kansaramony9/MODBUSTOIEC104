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
							<div class="box-body with-border">
								<div class="col-md-6">

									<table class="table table-bordered table-striped">
										<tr>
											<th>Server IP Address 1 (Primary)
												:
												</td>
											<td><input type="text" name="ip1" id="ip1" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip1']; ?>" required>

											</td>
										</tr>

										<tr>
											<th>Server IP Address 2 :</td>
											<td><input type="text" name="ip2" id="ip2" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip2']; ?>" required></td>
										</tr>
									</table>
								</div>
								<div class="col-md-6">

									<table class="table table-bordered table-striped">
										<tr>
											<th>Server IP Address 3 :</td>
											<td><input type="text" name="ip3" id="ip3" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip3']; ?>" required></td>
										</tr>

										<tr>
											<th>Server IP Address 4 :</th>
											<td><input type="text" name="ip4" id="ip4" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4" value="<?php echo $configDetails['ip4']; ?>" required></td>
										</tr>
									</table>
								</div>

							</div>
						</div>
					</div>

				</div>

				<!--TLS Row-->
				<div class="row">
					<div class="col-md-12">
							<div class="box">
								<div class="box-header with-border">
								<h3 class="box-title">TLS Configuration </h3>
								<div class="box-tools pull-right">

								</div>
							</div>
							<div class="box-body with-border">
								<div class="row">

									<div class="col-md-3">
										<table class="table table-bordered table-striped">
											<tr>
												<th>TLS Enable:</th>
												<td><select class="form-control select2" name="tls_enable" id="tls_enable" onchange="onTLSEnableChange(this)">
														<option value="1">True</option>
														<option value="0">False</option>
													</select></td>
											</tr>
										</table>
									</div>
								</div>

								<div class="row">
									<div class="col-md-6">
										<table class="table table-bordered table-striped">
											<tr>
												<th>Upload Own Key:</th>
												<td><input class="input-file" type="file" name="tls_own_key_file" id="tls_own_key_file"
												style="cursor:pointer" accept=".pem" >
											</td>
											</tr>
											<tr>
												<th>Upload Own Certificate:</th>
												<td><input class="input-file" type="file" name="tls_own_cert_file" id="tls_own_cert_file"
												style="cursor:pointer" accept=".crt" >
												</td>
											</tr>
											<tr>
												<th>TLS Minimum Support Version:</th>
												<td><select class="form-control select2" name="tls_min_version" id="tls_min_version">
														<option value="0">SSL v3.0</option>
														<option value="1">TLS v1.0</option>
														<option value="2">TLS v1.1</option>
														<option value="3">TLS v1.2</option>
														<option value="4">TLS v1.3</option>
													</select></td>
											</tr>
										</table>
									</div>
									<div class="col-md-6">
										<table class="table table-bordered table-striped">
											<tr>
												<th>Upload CA Certificate:</th>
												<td><input class="input-file" type="file" name="tls_ca_cert_file" id="tls_ca_cert_file"
												style="cursor:pointer" accept=".crt">
												</td>
											</tr>
											<tr>
												<th>Upload Allowed Certificate:</th>
												<td><input class="input-file" type="file" name="tls_allowed_cert_file" id="tls_allowed_cert_file"
														style="cursor:pointer" accept=".crt">
												</td>
											</tr>
										</table>
									</div>
								</div>
							</div>
						</div>
					</div>
				</div>
				<!-- \. TLS Row ends-->
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-body with-border">

								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										<tr>
											<th>Intermediate State Suppression Time (ms):</th>
											<td><input type="text" name="stime" id="stime" value="<?php echo $configDetails['stime']; ?>" class="slider form-control" readonly></td>
										</tr>
										<tr>
											<th>Select /Execute Time Out(sec):</th>
											<td><input type="text" name="outtime" id="outtime" value="<?php echo $configDetails['outtime']; ?>" class="slider form-control" readonly></td>
										</tr>
										<tr>
											<th>Default Command Type:</th>
											<td><select class="form-control select2" name="ctype" id="ctype" readonly>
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
				<div class="row">
					<div class="col-md-12">
						<div class="box">
							<div class="box-body with-border">
								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										<tr>
											<th>T0:</th>
											<td><input type="text" name="t0" id="t0" value="<?php echo $configDetails['t0']; ?>" class="slider form-control" required></td>
										</tr>
										<tr>
											<th>T2:</th>
											<td><input type="text" name="t2" id="t2" value="<?php echo $configDetails['t2']; ?>" class="slider form-control" required></td>
										</tr>
										<tr>
											<th>K:</th>
											<td><input type="text" name="k" id="k" value="<?php echo $configDetails['k']; ?>" class="slider form-control" required>
											</td>
										</tr>
									</table>
								</div>
								<div class="col-md-6">
									<table class="table table-bordered table-striped">
										<tr>
											<th>T1:</th>
											<td><input type="text" name="t1" id="t1" value="<?php echo $configDetails['t1']; ?>" class="slider form-control" required></td>
										</tr>
										<tr>
											<th>T3:</th>
											<td><input type="text" name="t3" id="t3" value="<?php echo $configDetails['t3']; ?>" class="slider form-control" required></td>
										</tr>
										<tr>
											<th>W:</th>
											<td><input type="text" name="w" id="w" value="<?php echo $configDetails['w']; ?>" class="slider form-control" required>
											</td>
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
											<th>ASDU Address:</th>
											<td><input type="text" name="asdu" id="asdu" value="<?php echo $configDetails['asdu']; ?>" class="slider form-control" required></td>
										</tr>
										<tr>
											<th>Periodic Enable:</th>
											<td><select class="form-control select2" id="penable" name="penable">
													<option value="0">True</option>
													<option value="1">False</option>
												</select> </td>
										</tr>
										<tr>
											<th>Periodic (in seconds):</th>
											<td><input type="text" name="p1" id="p1" value="<?php echo $configDetails['p1']; ?>" class="slider form-control" required></td>
										</tr>

									</table>
								</div>
								<div class="col-md-6">
									<table class="table table-bordered table-striped">

										
										<tr>
											<th>Connection Timeout(ms):</th>
											<td><input type="text" name="ctime" id="ctime" value="<?php echo $configDetails['ctime']; ?>" class="slider form-control" readonly></td>
										</tr>
										<tr>
											<th>Background Scan Enable:</th>
											<td><select class="form-control select2" id="bgscan_enable" name="bgscan_enable">
													<option value="0">True</option>
													<option value="1">False</option>
												</select> </td>
										</tr>
										<tr>
											<th>Background Scan(sec.):</th>
											<td><input type="text" name="p2" id="p2" value="<?php echo $configDetails['p2']; ?>" class="slider form-control" required></td>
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
	$('#tls_min_version').val("<?php echo $configDetails['tls_min_version']; ?>");
	$('#tls_enable').val("<?php echo $configDetails['tls_enable']; ?>").trigger('change');
</script>