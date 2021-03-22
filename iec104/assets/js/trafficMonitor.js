$.fn.dataTable.ext.errMode = 'none'
var mapIDList = {}
function initializeTable(tableID, tableData) {
    var dataset = new Array()

    showData = Object.keys(tableData).map(value => {
        row = tableData[value]
        var startAddress, nodeAddress, value, totalReg
        mapIDList[row.rowid] = row.map

        if (tableID.includes('modbus')) {
            nodeAddress = row.rowid
            startAddress = row.sadd
            totalReg = row.data_format > 2 ? row.len / 2 : row.len
        } else {
            nodeAddress = row.device
            startAddress = row.object_address
            totalReg = row.points
        }
        value = 0

        nodes = Array.from(
            {
                length: totalReg,
            },
            () => [nodeAddress, startAddress++, value]
        )

        dataset = [...dataset, ...nodes] //merges two array
    })
    // console.log(tableID)
    // console.log(dataset)

    setDatatableProperty(tableID, dataset)
    //$('#' + id).DataTable({ data: [] })
}

//initialize modbus and iec104 table
function setDatatableProperty(id, dataset) {
    var tbody = $('#' + id + ' tbody')

    //console.log(dataset);

    dataset.length === 0
        ? $('#' + id).DataTable({
              data: [],
          })
        : $('#' + id).DataTable({
              data: dataset,
              columns: [
                  {
                      title: 'Row Id',
                  },
                  {
                      title: 'Address',
                  },
                  {
                      title: 'Value',
                  },
              ],
          })
}

function getNTState(tableID, rowid) {
    return !tableID.includes('modbus')
        ? new Promise((resolve, reject) => {
              resolve('')
          })
        : new Promise((resolve, reject) => {
              $.ajax({
                  url: 'data_text/nt' + mapIDList[rowid] + '.txt',
                  success: function (data) {
                      resolve(data)
                  },
                  error: function (error) {
                      reject(error)
                  },
              })
          })
}
//ajax call to get data from text file and updates to table at specific interval
function updateTable(tableID, colID) {
    var table = $('#' + tableID).DataTable()
    //table.destroy();
    // $(table.column(2).nodes()).fadeIn("fast");
    table
        .column(colID)
        .data()
        .unique()
        .map(nodeAddress => {
            //fire ajax call for particular node address to get data from .txt file

            getNTState(tableID, nodeAddress)
                .then(ntState => {
                    fileName = tableID.includes('modbus')
                        ? 'id' + nodeAddress
                        : nodeAddress

                    $.ajax({
                        url: 'data_text/' + fileName + '.txt',
                        success: function (result) {
                            // alert(result)
                            if (result === '') {
                                console.log('empty')
                                return
                            } else {
                                console.log(
                                    `node address:: ${nodeAddress} ,, Data:: ${result}`
                                )
                            }

                            var resultArrayIndex = 0
                            // console.log(`node address:: ${nodeAddress}`)
                            // console.log(result)

                            resultArray = result.toLowerCase().includes('error')
                                ? ''
                                : result.split(',')

                            table
                                .rows()
                                .every(function (rowIdx, tableLoop, rowLoop) {
                                    var data = this.data()
                                    // console.log(data[colID])
                                    var value = data[colID]
                                    if (data[colID] === nodeAddress) {
                                        //console.log(rowIdx + "," + value + "," + nodeAddress)
                                        if (
                                            isNaN(resultArray[resultArrayIndex])
                                        ) {
                                            resultArrayIndex++
                                            return
                                        }
                                        table
                                            .cell({
                                                row: rowIdx,
                                                column: 2,
                                            })
                                            .data(
                                                // `${ntState == 1 ?
                                                // `<h1 class="label bg-red">Failed</h1> `:
                                                // `<h1 class="label bg-green">Success</h1>`}`

                                                `${
                                                    isNaN(
                                                        resultArray[
                                                            resultArrayIndex
                                                        ]
                                                    )
                                                        ? '0'
                                                        : parseFloat(
                                                              resultArray[
                                                                  resultArrayIndex++
                                                              ]
                                                          ).toFixed(2)
                                                }
                                                     ${
                                                         tableID.includes(
                                                             'modbus'
                                                         ) && ntState == 1
                                                             ? `<span class="label pull-right bg-red">Failed</span> `
                                                             : ``
                                                     }
                                                      `

                                                //                                                      `<span class="label pull-right bg-green">Success</span>`}
                                            ).draw
                                    }
                                }).draw
                        },
                    })
                })
                .catch(error => {
                    console.error(error)
                })
        })
    /* 
   *Old code getting data from text file using php by ajax calling 
  table
        .column(colID)
        .data()
        .unique()
        .map(nodeAddress => {
            //fire ajax call for particular node address to get data from .txt file
            $.ajax({
                method: 'post',
                data: {
                    ajaxTrafficMonitor: 'getDataToMonitor',
                    id: tableID.includes('modbus')
                        ? 'id' + nodeAddress
                        : nodeAddress,
                },
                success: function (result) {
                    // alert(result)
                    if (result === 'fail') {
                        return
                    }

                    var resultArrayIndex = 0
                    console.log(`node address:: ${nodeAddress}`)
                    console.log(result)

                    resultArray = result.toLowerCase().includes('error')
                        ? ''
                        : result.split(',')

                    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
                        var data = this.data()
                        // console.log(data[colID])
                        var value = data[colID]
                        if (data[colID] === nodeAddress) {
                            //console.log(rowIdx + "," + value + "," + nodeAddress)

                            table
                                .cell({
                                    row: rowIdx,
                                    column: 2,
                                })
                                .data(
                                    resultArray === ''
                                        ? 'null'
                                        : resultArray[resultArrayIndex++]
                                ).draw
                        }
                    }).draw
                },
            })
        })
*/
    //$(table.column(2).nodes()).fadeOut('fast')
}

$(function () {
    // setDatatableProperty("modbusMappingTable", []);
    // setDatatableProperty("iec104MapppingTable", []);

    $.ajax({
        dataType: 'json' /* enable this to get json */,
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxTrafficMonitor: 'getAllDetails',
        },
        success: function (data) {
            if (data === 'fail') {
                alert('Could not delete modbus device.')
            } else {
                //reloads table
                initializeTable('modbusMappingTable', data['Modbus_Table'])
                initializeTable('iec104MapppingTable', data['IEC104_Table'])

                setInterval(() => {
                    updateTable('modbusMappingTable', 0)
                }, 2000)
                setInterval(() => {
                    updateTable('iec104MapppingTable', 1)
                }, 2000)
            }
        },
    })
})
