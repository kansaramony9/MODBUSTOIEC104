<?php
require_once 'controller/init.php';
require_once 'controller/systemManagementController.php';
require_once 'functions.php';
require_once 'model/loginModel.php';

$loginModel = new LoginModel();
/* Ajax Calls handling */
if (isset($_POST) && !empty($_POST['ajaxCallSystemManagement'])) {

    //returns password to compare for new password
    if (strtolower($_POST['ajaxCallSystemManagement']) === "getpassword") {
        $result = json_encode($loginModel->getPassword($_SESSION['uname']));

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "changepassword") { //changes password
        $passwd = $_POST["newpass"];
        $result = $loginModel->updatePassword($_SESSION['uname'], $passwd);

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "getcurrentport") { //get current port
        $result = getCurrentPort();

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "setport") { //updates port
        $oldPort = $_POST["oldPort"];
        $newPort = $_POST["newPort"];
        $result = updatePort($oldPort, $newPort);

        $_POST = array();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "uploadfirmware") {
        //upload firmware file
        $array = $_FILES['firmwareFile'];

        $result = uploadFirmware($array);
    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "exportsettings") {
        //export settings
        $result = exportSettings();

    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "importsettings") {
        //uploads settings
        $array = $_FILES['importSettingsFile'];

        $result = importSettings($array);
    } else if (strtolower($_POST['ajaxCallSystemManagement']) === "loadfactorysettings") {
        //loads factory settings
        $result = loadFactorySettings();
    }

    echo $result;
    exit(); //returns response to the ajax
}
$loginModel = new LoginModel();

$oldPort = getCurrentPort();
?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php";?>

<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


	<!-- Main content -->
	<section class="content">

		<!-----------------Change Password---------------------->
		<div class="row">
			<!-- left column -->
			<div class="col-md-6">
				<div class="box box box-info">
					<div class="box-header with-border">
						<h3 class="box-title"><i class="fa fa-key" aria-hidden="true"></i> Change Password</h3>
					</div>
					<form role="form" class="form-horizontal" id="changePasswordForm" method="post">
						<div class="box-body">
							<div class="row">
								<div class="col-md-12">
									<div class="box-body table-responsive">
										<div class="col-md-2"></div>
										<div class="col-md-8">


											<table class="table table-bordered table-striped" id="example4">
												<tr>
													<th><i class="fa fa-user-circle-o fontawesome-size"></i></th>
													<td>admin</td>
												</tr>
												<tr>
													<th><i class="fa fa-lock fontawesome-size"></i> </th>
													<td>
														<div class="form-group input-sm">
															<div class="input-group" id="show_hide_password">
																<input class="form-control" type="password"
																	placeholder="Old Password" value="" name="oldpass"
																	id="oldpass" maxlength="8" required>
																<span class="input-group-addon">
																	<i class="fa fa-eye-slash" id="togglePassword1"></i>
																	<span>

															</div>
															<p class="text-red" id="oldPassErr"></p>

														</div>


													</td>
												</tr>
												<tr>
													<th><i class="fa fa-lock fontawesome-size"></i> </th>
													<td>
														<div class="form-group input-sm">
															<div class="input-group" id="show_hide_password">
																<input type="password" class="form-control"
																	placeholder="New Password" value="" name="newpass"
																	id="newpass" maxlength="8" required>
																<div class="input-group-addon">
																	<i class="fa fa-eye-slash" id="togglePassword2"></i>
																</div>
															</div>
															<p class="text-red" id="newPassErr"></p>

														</div>

													</td>
												</tr>
												<tr>
													<th><i class="fa fa-lock fontawesome-size"></i></th>
													<td>
														<div class="form-group input-sm">
															<div class="input-group" id="show_hide_password">
																<input type="password" class="form-control"
																	type="password" placeholder="Retype New Password" value=""
																	name="retypepass" id="retypepass" maxlength="8"
																	required>
																<div class="input-group-addon">
																	<i class="fa fa-eye-slash" id="togglePassword3"></i>

																</div>
															</div>
															<p class="text-red" id="retypeNewPassErr"></p>
														</div>
													</td>
												</tr>
											</table>


										</div>
									</div>
								</div>
							</div>
						</div>
						<div class="box-footer">
							<input class="btn btn-default btn-md" type="reset" value="Cancel">
							<button class="btn btn-success pull-right" type="submit">Change</button>
						</div>
					</form>
				</div>
			</div>
			<!-------------Web Management Port Settings---------------->

			<div class="col-md-5">
				<div class="box box-primary">
					<div class="box-header with-border">
						<h3 class="box-title"><i class="fa fa-plug" aria-hidden="true"></i> Web Management Port Settings
						</h3>
					</div>
					<form id="setPortForm" method="post">

						<div class="box-body">
							<div class="row">
								<div class="col-md-12">
									<div class="box-body table-responsive">
									<div class="col-md-12" id="reloadPageRow">
									<div class="alert alert-info">
										<i class="icon fa fa-info"></i>
										After few seconds page will be redirected to new port.
									</div>
								</div>

								<br />
								<br />
								<br />
										<div class="col-md-2"></div>
										<div class="col-md-7">

											<table class="table table-bordered table-striped" id="example5">
												<tr>
													<th>Current HTTP Port:</th>
													<td id="oldport"><?php echo $oldPort; ?></td>
												</tr>
												<tr>
													<th>Default HTTP Port (80) :</th>
													<td id="defaultport"><button class="btn btn-success"
															id="setDefaultPortButton">Set Default Port</button></td>
												</tr>
												<tr>
													<th>New HTTP Port:</th>
													<td><input type="number" name="http" value="" min="3000" max="65535"
															id="newHTTPPort" placeholder="Range: 3000 - 65535" required>
													</td>
												</tr>
												<input type="hidden" id="reloadPageLink" name="reloadPageLink"
													value="<?php echo "http://" . $_SERVER["SERVER_ADDR"] . ":" . $_SERVER["SERVER_PORT"] . "/iec104/home.php"; ?>">

											</table>



										</div>

										<!-- <div class="col-md-4" id="reloadPageRow">
											<p class="text-red pull-right">

											</p>
										</div> -->

									</div>

								</div>
							</div>
						</div>
						<div class="box-footer">
							<input class="btn btn-default btn-md" type="reset" value="Cancel">
							<button class="btn btn-success pull-right" type="submit">Apply</button>
						</div>
					</form>

				</div>
			</div>
		</div>


		<div class="row">
			<!-------------Update Firmware---------------->

			<div class="col-md-3">


				<div class="box box-primary">

					<div class="box-header with-border">
						<h3 class="box-title"><i class="fa fa-upload" aria-hidden="true"></i> Update Firmware</h3>
					</div>
					<form enctype="multipart/form-data" id="uploadFirmwareForm" method="post">

						<div class="box-body">
							<div class="row">
								<!-- <div class="col-md-11">
									<div class="box-body table-responsive"> -->
								<div class="col-md-12" id="reloadPageRow">
									<div class="alert alert-info">
										<i class="icon fa fa-info"></i>
										After firmware update system will be logged out.
									</div>
								</div>


								<div class="col-md-12">
									<!--<form enctype = "multipart/form-data"  action = "controller/update_firmware.py" method = "post"> -->
									<table class="table table-bordered table-striped" id="example6">
										<tr>
											<th>Select firmware to upload:</th>
											<td><input class="input-file" type="file" name="firmwareFile" id="uploadFirmwareFile"
													style="cursor:pointer" required>
											</td>
										</tr>

									</table>
								</div>



							</div>
							<!-- </div>
							</div> -->
						</div>
						<div class="box-footer">
							<input class="btn btn-default btn-md" type="reset" value="Cancel">
							<button class="btn btn-success pull-right" type="submit">Update</button>
						</div>
					</form>

				</div>
			</div>
			<!-------------Export Settings---------------->

			<div class="col-md-3">
				<div class="box box-success">
					<div class="box-header with-border">
						<h3 class="box-title"><i class="fa fa-spin fa-cog" aria-hidden="true"></i> Export Settings</h3>
					</div>
					<div class="box-body">
						<div class="row">
						<div class="col-md-12" id="reloadPageRow">
								<div class="alert alert-warning">
									<h4><i class="icon fa fa-warning"></i> Warning </h4>
									Exporting settings might take 1 or 2 minutes. Please don't reload.
								</div>
							</div>
							<div class="col-md-12">
								<center>
									<button id="exportSettingsButton" type="button" class="btn btn-success btn-lg"
										style="width: 60%;">
										<i class="fa fa-file-archive-o"></i> Export Settings
									</button></center>
							</div>
							</br></br></br>


						</div>
					</div>
				</div>
			</div>
			<!-------------Import Settings---------------->

			<div class="col-md-3">
				<div class="box box-success">

					<div class="box-header with-border">
						<h3 class="box-title"><i class="fa fa-spin fa-cog" aria-hidden="true"></i> Import Settings</h3>
					</div>
					<form enctype="multipart/form-data" id="importSettingsForm" method="post">

						<div class="box-body">
							<div class="row">
							<div class="col-md-12" id="reloadPageRow">
									<div class="alert alert-warning">
										<h4><i class="icon fa fa-warning"></i> Warning </h4>
										Importing settings might take few seconds.Please don't reload.
									</div>
								</div>
								<div class="col-md-12">
									<table class="table table-bordered table-striped" id="example8">
										<tr>
											<th>Settings file location:</th>
											<td><input type="file" style="cursor:pointer" name="importSettingsFile"
													id="importFile" required>
											</td>
										</tr>
									</table>


								</div>

							</div>
						</div>
						<div class="box-footer">
							<input class="btn btn-default btn-md" type="reset" value="Cancel">
							<button class="btn btn-success pull-right" type="submit">Import</button>
						</div>
					</form>

				</div>
			</div>
			<!-------------Load Factory Defaults---------------->

			<div class="col-md-3">
				<div class="box box-primary">
					<div class="box-header with-border">
						<h3 class="box-title"><i class="fa fa-repeat" aria-hidden="true"></i> Load Factory Defaults</h3>
					</div>
					<div class="box-body">
						<div class="row">
						<div class="col-md-12" id="reloadPageRow">
							<div class="alert alert-warning">

								<h4><i class="icon fa fa-warning"></i> Warning </h4>
								Loading default settings might take while. Please don't reload.
							</div>
						</div>
						<br /><br /><br />
							<div class="col-md-12">
								<center>


									<button class="btn btn-block btn-success btn-lg" type="submit"
										id="loadFactorySettingsButton" style="width: 60%;">
										<i class="fa fa-spin fa-refresh"></i> Load
										Default
									</button></center>
							</div>




						</div>



					</div>
				</div>
			</div>






			<!-- <div class="row">
			<form id="networkForm" method="post">

			</form>
		</div> -->

	</section>
	<!-- /.content -->
</div>
<!-- /.content-wrapper -->
<!-- Modals -->

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>



<script src="assets/js/system.js"></script>


</html>