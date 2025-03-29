<?php
$th2 = "<tr>
	<th>Srno</th>
	<th>Device</th>
	<th>Map Id</th>
	<th>Description</th>
	<th>ASDU Type</th>
	<th>Object Address</th>
	<th>No of Point</th>
	<th>Common ASDU</th>
	<th>Short Pulse</th>
	<th>Long Pulse</th>
	<th>Select Before Operate(Execute)</th>
	<th>Operate Parameter 1</th>
	<th>Operate Parameter 2</th>
<th>Action</th>
</tr>";

$tr2 = "<tr>";
$r = 1;

if (empty($iec104CmdMappedDeviceList)) {
	$tr2 = '';
}

$boolArray = ["False","True"];
// while ($r7 = $iec104MappedDeviceList->fetchArray(SQLITE3_ASSOC)) {
foreach ($iec104CmdMappedDeviceList as $mapid => $r7) {
	$operate1 = $r7['operate_p1'];
	$operate2 = $r7['operate_p2'];
	$deviceSplit = explode("-", $r7['device']);

	if(strcmp($deviceSplit[0], "DO") != 0){
		/* In UI the modbus address to be shown is to be incremented by 1 */
		$operate1 = intval($operate1) + 1;
		if($operate2 !== 'null'){
			$operate2 = intval($operate2) + 1;
		}
	}

	if($operate2 === 'null'){
		$operate2 = '-';
	}

	$tr2 .= "<td>" . $r . "</td>
			<td>" . $r7['device'] . "</td>
			<td>" . $r7['mapid'] . "</td>
			<td>" . $r7['description'] . "</td>
			<td>" . $asdu_types[$r7['slave_type']] . "</td>
			<td>" . $r7['object_address'] . "</td> 
			<td>" . $r7['points'] . "</td>
			<td>" . $r7['common_asdu'] . "</td>
			<td>" . $r7['short_pulse'] . " ms</td>
			<td>" . $r7['long_pulse'] . " ms</td>
			<td>" . $boolArray[intval($r7['select_before_execute'])] . "</td>
			<td>" . $operate1 . "</td>
			<td>" .  $operate2. "</td>
			<td>
				<a  title='Edit' data-toggle='modal' data-target='#editCmdMapModal' data-keyboard='false'  style='cursor: pointer;' onclick='getCmdMapDetails(\"" . $r7['mapid'] . "\")' >
					<i class='fa fa-edit'>
				</i></a>&nbsp;&nbsp;
				<a title='Delete'  style='cursor: pointer;' onclick='deleteCmdMapping(\"" . $r7['mapid'] . "\",\"" . $r7['device'] . "\")' >
					<i class='fa fa-trash-o' ></i>
				</a>
			</td>";
	$tr2 .= "</tr>";
	$r++;
}
$tblView = "<table id='example4' class='table table-bordered table-striped'
												width='100%'>
												<thead>$th2</thead>
												<tbody>$tr2</tbody>
											</table>";
