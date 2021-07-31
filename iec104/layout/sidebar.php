<?php
// $urlName = basename($_SERVER['REQUEST_URI']);
// $val = explode("/", $urlName);

?>

<aside class="main-sidebar">

  <section class="sidebar">
    <div class="user-panel">
      <div class="pull-left image">

      </div>
      <div class="pull-left info">

      </div>
    </div>


    <!-- Sidebar Menu -->
    <ul class="sidebar-menu" data-widget="tree">
      <li class="header">
        <font size=3% color="white">Welcome &nbsp;&nbsp;&nbsp; </font>
        <font size=3% color="dark-green"></font>
      </li>
      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "home.php") {echo "active";} else {echo "";}?>'>
        <a href="home.php">
          <i class="fa fa-home"></i>
          <span>Home</span>
        </a>
      </li>
      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "network.php") {echo "active";} else {echo "";}?>'>
        <a href="network.php">
          <i class="fa fa-globe"></i>
          <span>Network</span>
        </a>
      </li>
      <li
        class='<?php if (basename($_SERVER['PHP_SELF']) === "modbusmasterconfiguration.php") {echo "active";} else {echo "";}?>'>
        <a href="modbusmasterconfiguration.php">
          <i class="fa fa-cog"></i>
          <span>Modbus Master Configuration</span>
        </a>
      </li>
      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "iecConfig.php") {echo "active";} else {echo "";}?>'>
        <a href="iecConfig.php">
          <i class="fa fa-cog"></i>
          <span>IEC 104 Configuration</span>
        </a>
      </li>
      <?php
          $user =  $_SESSION["uname"];
          if($user === "digi")
          {
      ?>
        <li class='<?php if (basename($_SERVER['PHP_SELF']) === "modelConfig.php") {echo "active";} else {echo "";}?>'>
          <a href="modelConfig.php">
            <i class="fa fa-server"></i>
            <span>Model Configuration</span>
          </a>
        </li>
      <?php 
          }
      ?>

      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "profile.php") {echo "active";} else {echo "";}?>'>
        <a href="profile.php">
          <i class="fa fa-server"></i>
          <span>Protocol Configuration</span>
        </a>
      </li>

      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "trafficMonitor.php") {echo "active";} else {echo "";}?>'>
        <a href="trafficMonitor.php">
          <i class="fa fa-tachometer"></i>
          <span>Traffic Monitor</span>
        </a>
      </li>
      <li class="treeview" id="sub-menu">
      <a href="#"><i class="fa fa-link"></i> <span>System</span>
              <span class="pull-right-container">
                <i class="fa fa-angle-left pull-right"></i>
              </span>
            </a>
        <ul class="treeview-menu" >
          <li class='<?php if (basename($_SERVER['PHP_SELF']) === "system_devicename.php") {echo "active";} else {echo "";}?>'>
            <a href="system_devicename.php">
              <i class="fa fa-file-text"></i>
              <span>Device Name</span>
            </a>
          </li>
          <li class='<?php if (basename($_SERVER['PHP_SELF']) === "system_systemtime.php") {echo "active";} else {echo "";}?>'>
            <a href="system_systemtime.php">
              <i class="fa fa-calendar-times-o"></i>
              <span>System Time</span>
            </a>
          </li>
          <li class='<?php if (basename($_SERVER['PHP_SELF']) === "system_management.php") {echo "active";} else {echo "";}?>'>
            <a href="system_management.php">
              <i class="fa fa-tasks"></i>
              <span>Device Management</span>
            </a>
          </li>
        </ul>
      </li>
      <li class='<?php if (basename($_SERVER['PHP_SELF']) === "reboot.php") {echo "active";} else {echo "";}?>'>
        <a href="reboot.php">
          <i class="fa fa-refresh"></i>
          <span>Reboot</span>
        </a>
      </li>
    </ul>
    <!-- /.sidebar-menu -->
  </section>
  <!-- /.sidebar -->
</aside>
<script>
  pageName = "<?php echo basename($_SERVER['PHP_SELF']); ?>";
  if(["system_devicename.php","system_systemtime.php","system_management.php"].indexOf(pageName) !== -1){
    $("#sub-menu").addClass("treeview active menu-open");
  }else{
    $("#sub-menu").addClass("treeview");
  }

</script>