let MAX_ALLOWED_IEC104_POINTS = 16
var ROWS_PER_COLUMN = 10
const MAX_MAPPING_COLUMNS = 5

function showStructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).show()
    $(`#${formId} #structuredBlockPonts`).show()
    $(`#${formId} #unstructuredBlock`).hide()
}
function showUnstructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).hide()
    $(`#${formId} #structuredBlockPonts`).hide()
    $(`#${formId} #unstructuredBlock`).show()
}

$(function () {
    /* Show/Hide Structured/Unstructed address & points input field */
    // $('#objslaveaddtype,#eslaveadd').on('change', function () {
    //     const val = $(this).val()
    //     const formId = $(this).closest('form').attr('id')
    //     const modalId = $(this).closest('div.modal.fade').attr('id')
    //     console.log(`obj addr type selected : ${val}`)
    //     console.log()
    //     console.log($(`#${modalId} #structuredBlock`))
    //     console.log($(`#${modalId} #unstructuredBlock`))
    //     if (val == 1) {
    //         console.log('Showing Structed & Hiding Unstructed 1')
    //         showStructuredBlock(formId)
    //     } else {
    //         console.log('Showing Unstructed & Hiding Structed 0')
    //         showUnstructuredBlock(formId)
    //     }
    // })

    $('form #addModbusIEC104AddrBtn').on('click', function (e) {
        e.preventDefault()
        console.log('addipport  element clicked')
        const formId = $(this).closest('form').attr('id')
        console.log(formId)
        appendMappingAddressElement(formId)
    })

    $('form #modbusIEC104AddrMapDiv').on('click', '.deleteBtn', function (e) {
        e.preventDefault()
        console.log('deleteing')
        const deletedRowId =
            +$(this).attr('data-id') /* Getting Row id to delete*/
        const formId = $(this).closest('form').attr('id')
        const slaveType = getSelected104SlaveType(formId)
        const prevColId = +$(this)
            .closest('div[data-col-id]')
            .attr('data-col-id')

        console.log(deletedRowId)
        console.log(
            $(`#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${deletedRowId}`)
        )
        /* Deleting Row */
        $(
            `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${prevColId} #addrMapRow_${deletedRowId}`
        ).remove()

        /* Getting total row length */
        const totalMappingRows = $(
            `#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`
        ).length

        if (totalMappingRows < MAX_ALLOWED_IEC104_POINTS) {
            console.log('Showing ADD Button.')
            $(`#${formId} #addModbusIEC104AddrBtn`).prop('disabled', false)
            $(`#${formId} #addModbusIEC104AddrBtn`).show()
        }
        console.log(totalMappingRows)

        if (totalMappingRows < 1) {
            appendMappingAddressElement(formId)
        } else if (deletedRowId < MAX_ALLOWED_IEC104_POINTS) {
            // $(`#${formId} #addModbusIEC104AddrBtn`).show()
            // $(`#${formId} div[id^=addrMapRow_2] input[id="modbus_p0_2"]`).attr({
            //     id: 'modbus_p0_1',
            //     name: 'modbus_p0_1',
            // })
            // $(`#${formId} div[id^=addrMapRow_2] input[id="iec1042"]`).attr({
            //     id: 'iec1041',
            //     name: 'iec1041',
            // })
            // $(`#${formId} div[id^=addrMapRow_2]`).attr({
            //     id: 'addrMapRow_1',
            //     'data-row-id': '1',
            // })

            // console.log($(`#${formId} #modbusIEC104AddrMapDiv`).children())

            console.log('---------------------------------')
            console.log(
                $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`)
            )
            let ttt = 0
            $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).each(
                (index, ele) => {
                    // console.log(
                    //     `${$(ele).attr('data-row-id')} == ${$(ele).data(
                    //         'row-id'
                    //     )} `
                    // )
                    ttt++
                }
            )
            console.log(ttt)
            console.log(
                $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`)
            )

            console.log('---------------------------------')
            $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).each(
                (index, ele) => {
                    const currentRowId = +$(ele).attr('data-row-id')
                    const currentColId = +$(ele)
                        .closest('div[data-col-id]')
                        .attr('data-col-id')
                    // const currentColId = Math.ceil(currentRowId/ROWS_PER_COLUMN)
                    const newRowId = index + 1
                    const newColId = Math.ceil(newRowId / ROWS_PER_COLUMN)

                    console.log(
                        `row id : ${currentRowId} ,colid : ${currentColId}`
                    )
                    if (currentRowId < deletedRowId) {
                        return
                    }
                    // console.log($(ele).find('span'))

                    $(ele)
                        .find(':input:eq(0)')
                        .attr({
                            id: 'modbus_p0_' + newRowId,
                            name: 'modbus_p0_' + newRowId,
                        })

                    $(ele).attr({
                        id: 'addrMapRow_' + newRowId,
                        'data-row-id': newRowId,
                    })

                    $(ele).find('.deleteBtn').attr({
                        id: newRowId,
                        'data-id': newRowId,
                    })

                    /* Updating modbus point 1 row index*/
                    $(ele).find('span').text(newRowId)
                    console.log($(ele).find('span'))

                    /* For Double Point */
                    if (slaveType >= 4 && slaveType <= 6) {
                        $(ele)
                            .find(':input:eq(1)')
                            .attr({
                                id: 'modbus_p1_' + newRowId,
                                name: 'modbus_p1_' + newRowId,
                            })

                        $(ele)
                            .find(':input:eq(2)')
                            .attr({
                                id: 'iec104_' + newRowId,
                                name: 'iec104_' + newRowId,
                            })
                    } else {
                        $(ele)
                            .find(':input:eq(1)')
                            .attr({
                                id: 'iec104_' + newRowId,
                                name: 'iec104_' + newRowId,
                            })
                    }

                    if (currentColId == newColId) {
                        return
                    }

                    /* Deleting updated row from previous column */
                    $(
                        `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${currentColId} #addrMapRow_${currentRowId}`
                    ).remove()

                    /* Adding updated row to new column id */
                    $(
                        `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${newColId}`
                    ).append(ele)

                    // $(ele).find(':input:eq(0)')
                    // $(ele).find('nth').attr({
                    //         id: 'modbus_p0_'+index,
                    //         name: 'modbus_p0_1'+index,
                    //     })
                }
            ) //end of each

            // /* Deleting column */
            // if(totalMappingRows )
            console.log('-----------------')
        }
    })
})

/**
 * Returns id number  of ip and port element added
 * @param {*} formId
 * @returns
 */
function appendMappingAddressElement(
    formId,
    iec104Address = null,
    modbusPoint1 = null,
    modbusPoint2 = null
) {
    const slaveType = getSelected104SlaveType(formId)
    const bitMaskingAvail = isBitMaskingEnabled(formId)
    const objAddrId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false

    let colId = 1

    let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv  div[data-row-id]`)
        .length
        ? +$(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).length
        : 0

    let htmlEle = ''

    // let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).data(
    //     'id'
    // )
    //     ? +$(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).attr('data-id')
    //     : 0

    console.log('Total Rows before inserting : ' + totalRows)

    // if (totalRows == 0) {
    //     modbusAddress = $(`#${formId} #modbusAddress`).attr('data-modbus-addr')
    //     iec104Address = $(`#${formId} #${objAddrId}`).attr('data-object-address')
    // } else {
    //     modbusAddress = $(
    //         `#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${totalRows} #modbus_p0_${totalRows}`
    //     ).val()
    //     iec104Address = $(
    //         `#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${totalRows} #iec104_${totalRows}`
    //     ).val()
    // }

    totalRows++

    colId = Math.ceil(totalRows / ROWS_PER_COLUMN)

    if (slaveType >= 1 && slaveType <= 3) {
        if (iec104Address == null) {
            modbusPoint1 = getNextAddress(formId, 0)
            iec104Address = getNextAddress(formId, 1)
        }
        htmlEle = getSinglePointHTMLEle(
            modbusPoint1,
            iec104Address,
            totalRows,
            formId
        )
    } else if (isDoublePoint) {
        if (iec104Address == null) {
            modbusPoint1 = getNextAddress(formId, 0)
            modbusPoint2 = getNextAddress(formId, 1, modbusPoint1)
            iec104Address = getNextAddress(formId, 2)
        }
        htmlEle = getDoublePointHTMLEle(
            modbusPoint1,
            modbusPoint2,
            iec104Address,
            totalRows,
            formId
        )
    } else {
        if (iec104Address == null) {
            modbusPoint1 = getNextAddress(formId, 0)
            iec104Address = getNextAddress(formId, 1)
        }
        htmlEle = getAnalogHTMLEle(
            modbusPoint1,
            iec104Address,
            totalRows,
            formId
        )
    }

    // console.log(htmlEle)
    // $(`#${formId} #modbusIEC104AddrMapDiv`).find('div').last().css({
    //     'flex-direction': 'column-reverse',
    // })

    console.log(isMappingColumnPresent(formId, colId))
    /* Creating column for dividing rows in equal part if col is not created*/
    if (
        !isMappingColumnPresent(formId, colId) &&
        (totalRows % ROWS_PER_COLUMN == 1 || ROWS_PER_COLUMN == 1)
    ) {
        $(`#${formId} #modbusIEC104AddrMapDiv`).append(
            getColumnDivHTMLElements(colId, isDoublePoint)
        )
    }

    $(`#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${colId}`).append(htmlEle)

    console.log('Total Rows after inserting : ' + totalRows)
    console.log($(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`))

    if (totalRows >= MAX_ALLOWED_IEC104_POINTS) {
        console.log('MAX LIMIT REACHED! Hiding ADD Button.')
        $(`#${formId} #addModbusIEC104AddrBtn`).prop('disabled', true)
        $(`#${formId} #addModbusIEC104AddrBtn`).hide()
    } else {
        $(`#${formId} #addModbusIEC104AddrBtn`).prop('disabled', false)
        $(`#${formId} #addModbusIEC104AddrBtn`).show()
    }

    return totalRows
}

function generateUnstrucuturedRowsForEditModal(res, formId) {
    clearAllMappings('editMapModalForm')

    let returnModbusAddress = null,
        returnStartBitNo = null,
        returnIEC104Address = null
    const mappedData = MODBUS_MAPPED_DATA.filter(
        obj => obj.rowid == res['device'] && obj.mapid == res['mapid']
    )
    const isBitMaskingEnabled = res['bit_masking'] == 1 ? true : false
    const isDoublePoint =
        +res['slave_type'] >= 4 && +res['slave_type'] <= 6 ? true : false
    const totalMappedPoints = +res['points']

    returnModbusAddress = mappedData[0]['modbus_addr']
    returnIEC104Address = mappedData[0]['object_address']
    if (isBitMaskingEnabled) {
        returnStartBitNo = mappedData[0]['bit_no']
    }
    if (res['address_type'] == 0) {
        for (
            let i = 0, iec104Index = 0;
            iec104Index < totalMappedPoints;
            i++, iec104Index++
        ) {
            if (isBitMaskingEnabled && !isDoublePoint) {
                /* Single Point Adding New Row */
                appendMappingAddressElement(
                    formId,
                    +mappedData[iec104Index]['object_address'],
                    +mappedData[i]['bit_no']
                )
            } else if (isBitMaskingEnabled && isDoublePoint) {
                /* Double Point Adding New Row */
                appendMappingAddressElement(
                    formId,
                    +mappedData[iec104Index]['object_address'],
                    +mappedData[i++]['bit_no'],
                    +mappedData[i]['bit_no']
                )
            } else {
                /* Modbus Address Adding New Row */
                appendMappingAddressElement(
                    formId,
                    +mappedData[iec104Index]['object_address'],
                    +mappedData[i]['modbus_addr']
                )
            }
        }
    }
    return [returnModbusAddress, returnStartBitNo, returnIEC104Address]
}

function clearAllMappings(formId) {
    $(`#${formId} #modbusIEC104AddrMapDiv`).empty()
}

function setAllowedIEC104Points(formId, findModbusAddrPoints = null) {
    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
    const slaveType = getSelected104SlaveType(formId)
    const selectedDevice = getSelected104SlaveDevice(formId)
    const iec104Points = getIEC104MaxPointsForSelectedType(formId)
    const bitMaskingBitId = 'modbusStartBitNo'
    const modbusData = getModbusPointsByRowId('example1', 0, selectedDevice)
    const isRegister =
        modbusData.length && modbusData[2].toLowerCase().includes('register')
            ? true
            : false

    console.log('Setting Allowed Max Points for device ' + selectedDevice)
    if (selectedDevice.includes('AI-') || selectedDevice.includes('DI-')) {
        MAX_ALLOWED_IEC104_POINTS = 1
    } else {
        let [lastModbusAddr, remainingModbusPoints] =
            getModbusLastAddressAndRemainingPoints(
                formId,
                selectedDevice,
                findModbusAddrPoints
            )

        console.log('Remaining Points : ' + remainingModbusPoints)
        console.log('IEC104 Max points allowed : ' + iec104Points)

        /* If bitmasking is enabled */
        if (isBitMaskingEnabled(formId)) {
            /* Getting unmapped starting bit no and remaining bits count for given modbus address */
            const [startingBitNo, bitCount] =
                getModbusLastBitPointAndRemainingPoints(
                    formId,
                    selectedDevice,
                    lastModbusAddr
                )

            remainingModbusPoints = bitCount
            /* If bitCount is not 0 then only set start bit no */
            if (bitCount != 0) {
                $(`#${formId} #${bitMaskingBitId}`).val(startingBitNo)
                $(`#${formId} #${bitMaskingBitId}`).attr('min', startingBitNo)
            }
        }

        /* For Double Point ASDU Type it requires 2 modbus bit so 1/2 of actual points */
        if (slaveType >= 4 && slaveType <= 6) {
            remainingModbusPoints = Math.floor(remainingModbusPoints / 2)
        }

        /** Hiding Double point selection if point is 1
         *  for register when bitmasking is enabled
         *  & coil / input status
         * */
        if ((isRegister && isBitMaskingEnabled(formId)) || !isRegister) {
            toggleSinglePointTypes(
                formId,
                remainingModbusPoints == 1 ? true : false
            )
        }

        MAX_ALLOWED_IEC104_POINTS =
            remainingModbusPoints < iec104Points
                ? remainingModbusPoints
                : iec104Points

        $(`#${formId} #modbusAddress`).attr('data-modbus-addr', lastModbusAddr)
        $(`#${formId} #modbusAddress`).val(lastModbusAddr)
    }

    /* Dividing rows insertion into equal parts to be shown within each column */
    ROWS_PER_COLUMN = Math.ceil(MAX_ALLOWED_IEC104_POINTS / MAX_MAPPING_COLUMNS)

    console.log('MAX_ALLOWED_IEC104_POINTS = ' + MAX_ALLOWED_IEC104_POINTS)
    $(`#${pointsId}`).attr('max', MAX_ALLOWED_IEC104_POINTS)
    $(`#${pointsId}`).val(MAX_ALLOWED_IEC104_POINTS)
}

function getModbusLastBitPointAndRemainingPoints(
    formId,
    rowid,
    inputModbusAddr,
    checkStartBitNo = null
) {
    let mappedList = [],
        unmappedList = [],
        temp = null,
        tempArr,
        startBitNo,
        remainingPoints
    const slaveType = getSelected104SlaveType(formId)
    const mapid = formId.includes('add') ? -1 : +$(`#${formId} #mapid`).val()

    const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false

    inSequence = false
    temp = checkStartBitNo
    inputModbusAddr = +inputModbusAddr

    rowid = +rowid

    if (MODBUS_MAPPED_DATA != null) {
        mappedList = sortAscending(
            getKeyByValue(
                MODBUS_MAPPED_DATA.filter(
                    obj =>
                        inputModbusAddr == obj['modbus_addr'] &&
                        rowid == obj['rowid'] &&
                        mapid != obj['mapid']
                ),
                'bit_no'
            )
        )
    }

    unmappedList = getConsecutiveArr(
        sortAscending(
            diffArray(
                Array.from({ length: 16 }).map((_, index) => index),
                mappedList
            )
        ),
        formId
    )

    tempArr = unmappedList

    if (checkStartBitNo != null && !mappedList.includes(checkStartBitNo)) {
        /* IF check start bit is not in range or already mapped then start from beginning 0 */
        if (
            !Array.from({ length: 16 })
                .map((_, index) => index)
                .includes(checkStartBitNo)
        ) {
            checkStartBitNo = 0
        }

        // unmappedList =

        unmappedList = getConsecutiveArr(
            sortAscending(
                diffArray(
                    Array.from({ length: 16 }).map((_, index) => index),
                    mappedList
                )
            ),
            formId,
            checkStartBitNo
        )

        // temp = checkStartBitNo

        /* Returns array of bits in sequence starting from checking bit no*/
        // unmappedList = unmappedList.filter((bitNo, index) => {
        //     /* Skips for all bitNo less than checking bit no */
        //     if (bitNo < checkStartBitNo) {
        //         return false
        //     }

        //     /* Returns true if current bit no and bit no to be checked are in consecutive order */

        //     return bitNo == temp++
        // })

        // if (unmappedList.length <= 1) {
        if (isDoublePoint && unmappedList.length <= 1) {
            unmappedList = tempArr
        }
    }

    startBitNo = unmappedList[0]
    remainingPoints = unmappedList.length

    return [startBitNo, remainingPoints]
}

function getModbusLastAddressAndRemainingPoints(
    formId,
    rowid,
    findModbusAddrPoints = null
) {
    let mappedPoints = 0
    let returnModbusAddress = null,
        returnRemainingPoints = 0,
        noModbusAddrFound = true
    const slaveType = getSelected104SlaveType(formId)
    const bitMaskingEnabled = isBitMaskingEnabled(formId)
    const rowidData = getModbusPointsByRowId('example1', 0, rowid)
    const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false
    const mapid = formId.includes('add') ? -1 : +$(`#${formId} #mapid`).val()
    const isRegister = rowidData[2].toLowerCase().includes('register')
        ? true
        : false
    const modbusArrList = range(
        +rowidData[5],
        +rowidData[5] + +rowidData[6] - 1
    )

    let modbusStartAddress =
        findModbusAddrPoints != null &&
        modbusArrList.includes(findModbusAddrPoints)
            ? findModbusAddrPoints
            : +rowidData[5]

    const modbusEndAddress = +rowidData[5] + +rowidData[6] - 1

    const availableModbusPoints = +rowidData[6]

    returnModbusAddress = modbusStartAddress
    returnRemainingPoints = bitMaskingEnabled ? 16 : +rowidData[6]

    if (MODBUS_MAPPED_DATA != null) {
        const mappedList = [
            ...new Set(
                getKeyByValue(
                    MODBUS_MAPPED_DATA.filter(obj => {
                        return obj.mapid != mapid
                    }),
                    'modbus_addr'
                )
            ),
        ]
        const unmappedList = getConsecutiveArr(
            sortAscending(diffArray(modbusArrList, mappedList)),
            formId,
            modbusStartAddress
        )

        /* Iterating every modbus address for given row id and searching for its mapping */
        for (
            let index = modbusStartAddress;
            index <= +rowidData[5] + availableModbusPoints - 1;
            index++
        ) {
            let bitNoExist = false
            /* Get no. of points mapped for a given modbus address. For Single/Double Point returns no. of bit mapped and for others ASDUs returns 1 for given modbus address */
            mappedPoints = MODBUS_MAPPED_DATA.filter(obj => {
                if (obj.modbus_addr == index && obj['mapid'] != mapid) {
                    if (obj['bit_no']) {
                        bitNoExist = true
                    }
                    return true
                }
                return false
            }).length

            /**If Bit Masking is enabled for Holding Register and mapped points for current address is less than 16 (total data bits, as each modbus address comprised of 2-byte data)
             *
             * */
            if (bitMaskingEnabled && bitNoExist && mappedPoints != 16) {
                getKeyByValue(
                    MODBUS_MAPPED_DATA.filter(
                        obj =>
                            obj['modbus_addr'] == rowidData[5] &&
                            obj['mapid'] != mapid
                    ),
                    'bit_no'
                )

                /* modbus address that still has bits to be mapped */
                returnModbusAddress = index
                /* bits remaining after mapping*/

                returnRemainingPoints = 16 - mappedPoints

                /* If ASDU type is single point or if double point then remaining points mus bt in multiple of 2 */
                if (
                    !isDoublePoint ||
                    (isDoublePoint && returnRemainingPoints % 2 == 0)
                ) {
                    noModbusAddrFound = false
                    break
                }
            } else if (mappedPoints == 0) {
                /* For Coil Status / Holding Register if current address has no mapping */
                returnModbusAddress = index

                let t1 = availableModbusPoints
                t2 = index - unmappedList[0]
                t3 = mappedList.length

                returnRemainingPoints =
                    availableModbusPoints -
                    (index - unmappedList[0]) -
                    mappedList.length

                // returnRemainingPoints =
                //     availableModbusPoints -
                //     [...new Set(MODBUS_MAPPED_DATA.filter(obj => {
                //         return obj.rowid == rowid
                //     })).length
                noModbusAddrFound = false
                break
            }
        }
        if (noModbusAddrFound) {
            ;[returnModbusAddress, returnRemainingPoints] =
                getModbusLastAddressAndRemainingPoints(formId, rowid)
        }
    } else {
        returnRemainingPoints =
            availableModbusPoints - (modbusStartAddress - +rowidData[5])
    }
    console.log(returnModbusAddress)
    console.log(returnRemainingPoints)
    // console.log('ModbusPoints : ' + modbusPoints)
    // console.log('Mapped Points :' + mappedPoints)
    // console.log('Remaining Points :' + (modbusPoints - mappedPoints))
    return [returnModbusAddress, returnRemainingPoints]
}

/* filters array and returns elements that arein sequence */
function getConsecutiveArr(dataArr, formId, startNo = null) {
    const addrType = getSelectedAddressType(formId)
    let consecutiveArr = null
    consecutiveArr = dataArr
    let skipIndex = false

    if (startNo != null) {
        dataArr = dataArr.filter(n => n >= startNo)
    }
    if (addrType == 1) {
        consecutiveArr = []
        consecutiveArr.push(dataArr[0])
        dataArr.slice(1).map(function (n, i) {
            console.log(
                `index: ${i} ,current value : ${n}, previous value : ${dataArr[i]}, skipIndex : ${skipIndex}`
            )
            if (skipIndex) {
                return
            }

            if (n - dataArr[i] == 1) {
                consecutiveArr.push(n)
            } else {
                skipIndex = true
            }
        })
        // consecutiveArr = consecutiveArr.filter(
        //     (value, index) => index == 0 || differenceAry[index - 1] == 1
        // )
    }
    return consecutiveArr
}
function getLastObjectAddress(formId, findObjectAddrPoints = null) {
    let mappedPoints = 0
    let returnObjectAddress = null,
        unmappedObjAddrList = []

    const slaveType = getSelected104SlaveType(formId)
    const bitMaskingEnabled = isBitMaskingEnabled(formId)
    const rowidData = getModbusPointsByRowId('example1', 0, rowid)
    const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false
    // let lastObjectAddr = OBJECT_ADDRESS_LIST != null ? OBJECT_ADDRESS_LIST.pop() :

    returnObjectAddress =
        findObjectAddrPoints != null
            ? findObjectAddrPoints
            : +$(`#${objectAddressId}`).attr('data-object-address')

    unmappedObjAddrList = range(
        returnObjectAddress,
        returnObjectAddress + MAX_ALLOWED_IEC104_POINTS - 1
    )

    if (OBJECT_ADDRESS_LIST != null) {
        if (
            unmappedObjAddrList.some(objAddr =>
                OBJECT_ADDRESS_LIST.includes(objAddr)
            )
        ) {
            returnObjectAddress =
                +OBJECT_ADDRESS_LIST[OBJECT_ADDRESS_LIST.length - 1] + 1
        }
    }
    console.log(returnObjectAddress)
    return returnObjectAddress
}
function getModbusRemainingPointsCount(formId, rowid) {
    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
    const slaveType = getSelected104SlaveType(formId)
    const modbusPoints = +$(`#${pointsId}`).attr('data-modbus-points')

    let mappedPoints = 0

    const bitMaskingAvail = isBitMaskingEnabled(formId)

    $(`#example3`)
        .DataTable()
        .rows()
        .every(function (rowIdx, tableLoop, rowLoop) {
            const d = this.data()

            /* Matching rowid with all iec104 mapped rows */
            if (+rowid == +d[1]) {
                /* Adding modbus points for mapped row */
                mappedPoints = mappedPoints + +d[6]
            }
        })

    /**
     * Since Bitmasking set to true maximum allowed points is 16 which is 2-byte length for 1 single address
     *
     */
    if (bitMaskingAvail) {
        return 16
    }

    // console.log('ModbusPoints : ' + modbusPoints)
    // console.log('Mapped Points :' + mappedPoints)
    // console.log('Remaining Points :' + (modbusPoints - mappedPoints))
    return modbusPoints - mappedPoints
}

function getIEC104MaxPointsForSelectedType(formId) {
    const slaveType = +getSelected104SlaveType(formId)
    const addressType = +getSelectedAddressType(formId)
    console.log('@Slave Type : ' + slaveType)
    let iec104Points = 0

    /* Single Point without time tag */
    if (slaveType == 1) {
        /* Structured */
        if (addressType == 1) {
            iec104Points = 127
        } else {
            /* Unstructured */
            iec104Points = 81
        }
    } else if (slaveType == 2) {
        /* single point with cp56time time tag */
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 3) {
        /*single point with cp24time time tag */
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 4) {
        /*double point with out time tag */
        if (addressType == 1) {
            iec104Points = 127
        } else {
            iec104Points = 81
        }
    } else if (slaveType == 5) {
        /*double point with cp56time time tag */
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 6) {
        /*double point with cp24time time tag*/
        if (addressType == 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType == 7) {
        /*Mesasurd scaled point with out time tag*/
        if (addressType == 1) {
            iec104Points = 80
        } else {
            iec104Points = 40
        }
    } else if (slaveType == 8) {
        /*Mesasurd scaled point with cp56time time tag*/
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType == 9) {
        /*Mesasurd scaled point with cp24time time tag */
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType == 10) {
        /*Mesasurd short (float) point with out time tag*/
        if (addressType == 1) {
            iec104Points = 48
        } else {
            iec104Points = 30
        }
    } else if (slaveType == 11) {
        /*Mesasurd short (float) point with cp56time time tag*/
        if (addressType == 1) {
            iec104Points = 20
        } else {
            iec104Points = 16
        }
    } else if (slaveType == 12) {
        /*Mesasurd short (float) point with cp24time time tag*/
        if (addressType == 1) {
            iec104Points = 20
        } else {
            iec104Points = 16
        }
    } else if (slaveType == 13) {
        /*Mesasurd normalized point with out time tag*/
        if (addressType == 1) {
            iec104Points = 80
        } else {
            iec104Points = 40
        }
    } else if (slaveType == 14) {
        /*Mesasurd normalized point with cp56time time tag*/
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType == 15) {
        /*Mesasurd normalized point with cp24time time tag*/
        if (addressType == 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    }
    return iec104Points
}
/**
 *
 * @param {*} formId
 * @param {*} point Point id. 0 - Modbus Point 1 (Single Point /Double Point 0), 1 - Modbus Point 2(Double Point 2), 2 = IEC104 Address input no.
 * @param {*} check checking flag for input textbox
 * @param {*} checkValue input value to be checked
 * @returns
 */
function getNextAddress(
    formId,
    point,
    doublePoint0Val = null,
    checkRowId = null,
    check = false,
    checkValue = null
) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)
    const slaveType = getSelected104SlaveType(formId)
    const slaveDevice = getSelected104SlaveDevice(formId)
    const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    const mapid = formId.includes('add') ? -1 : +$(`#${formId} #mapid`).val()
    const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false

    let lastObjectAddress = +$(`#${objectAddressId}`).attr(
        'data-object-address'
    )
    let addedList = [],
        mapppedList = [],
        unmappedList = [],
        modbusData = [],
        res = []

    if (slaveDevice.includes('AI-') || slaveDevice.includes('DI-')) {
        return false
    }
    let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv  div[data-row-id]`)
        .length
        ? $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).length
        : 0

    modbusData = getModbusPointsByRowId('example1', 0, slaveDevice)

    console.log($(`#${formId} div[data-row-id]`).find(`:input:eq(${point})`))

    if (doublePoint0Val != null) {
        addedList.push(doublePoint0Val)
    }

    if (totalRows != 0) {
        if (isDoublePoint && point != 2) {
            $(`#${formId} div[data-row-id]`).each((index, ele) => {
                const pt1Val = +$(ele).find(':input:eq(0)').val()
                const pt2Val = +$(ele).find(':input:eq(1)').val()
                const currentRowId = +$(ele).attr('data-row-id')

                if (check && checkRowId == currentRowId) {
                    return
                }
                // /**
                //  * If point is 1 or checking is enabled and
                //  * current iteration row id and row id are same and
                //  * checking input is double point 0 then skip it and add double point 1 input value
                //  **/

                // if (check && checkRowId == currentRowId && point == 0) {
                //     addedList.push(pt1Val)
                //     return
                // }

                // /**
                //  * If checking is enabled and
                //  * current iteration row id and row id are same and
                //  * checking input is double point 1 then skip it and add double point 0 input value
                //  **/
                // if (check && checkRowId == currentRowId && point == 1) {
                //     addedList.push(pt2Val)
                //     return
                // }

                addedList.push(pt1Val)
                addedList.push(pt2Val)

                // console.log($(ele).find(':input:eq(1)'))
                // const p0 =
                // const p1 = $(ele).find(':input:eq(1)').val()
            })
        } else {
            $(`#${formId} div[data-row-id]`)
                .find(`:input:eq(${point})`)
                .each((index, ele) => {
                    const currentRowId = +$(ele)
                        .closest('div[data-row-id]')
                        .attr('data-row-id')

                    /* If checking rowid is given then get added value except current row */
                    if (check && checkRowId == currentRowId) {
                        return
                    }
                    const inputVal = +$(ele).val()
                    addedList.push(inputVal)
                })
        }
    }
    addedList = sortAscending([...new Set(addedList)])

    const isRegister = modbusData[2].toLowerCase().includes('register')
        ? true
        : false
    /* IEC104 Address checking*/
    /**
     * 1st Condition is to check if selected ASDU Type is Double point then total 3 input (2 modbus point + 1 iec104 )
     * 2nd condition is for other asdu type where there are only 2 points (1 modbus & 1 iec104 address)
     */
    if ((isDoublePoint && point == 2) || (!isDoublePoint && point == 1)) {
        /* If no mapping found then return modbus starting address */
        if (OBJECT_ADDRESS_LIST != null) {
            mapppedList = OBJECT_ADDRESS_LIST
        }

        if (check) {
            /* Checking if input object address is not in range of 0 to 65535 */
            if (checkValue < 1 || checkValue > 65535) {
                /* Returning last added object address incremented by 1 or if not then last object address inserted */
                return addedList.length
                    ? addedList[addedList.length - 1]
                    : lastObjectAddress
            }
            lastObjectAddress = checkValue
        } else if (addedList.length != 0) {
            lastObjectAddress = +$(`#${formId} #modbusIEC104AddrMapDiv`)
                .find(`#iec104_${totalRows}`)
                .val()
        }
        // unmappedList = sortAscending(
        //     diffArray(range(lastObjectAddress, 65535), mapppedList)
        // )
        for (let index = lastObjectAddress; index <= 65535; index++) {
            if (!mapppedList.includes(index) && !addedList.includes(index)) {
                return index
            } else {
                console.error('Object Address is already used')
            }
        }

        // unmappedList = sortAscending(
        //     diffArray(range(lastObjectAddress, 65535), mapppedList)
        // )
    } else {
        /* Modbus Address checking */
        const inputModbusAddr = +$(`#${formId} #modbusAddress`).val()

        /* BitMasking point checking*/
        if (bitMaskingAvail) {
            /* For checking of double point Value 1 adding double point 0 value */

            /* If no mapping found then return bit 0 */
            if (MODBUS_MAPPED_DATA != null) {
                /* Filtering Modbus json object by selected address and getting mapped bit points */

                mapppedList = sortAscending(
                    getKeyByValue(
                        MODBUS_MAPPED_DATA.filter(
                            obj =>
                                inputModbusAddr == obj['modbus_addr'] &&
                                mapid != obj['mapid']
                        ),
                        'bit_no'
                    )
                )
            }

            /* Getting unmappped list of bits */

            unmappedList = sortAscending(
                diffArray(
                    Array.from({ length: 16 }).map((_, index) => index),
                    mapppedList
                )
            )

            // /* Getting  bits  array remaining to be added */
            // res = sortAscending(diffArray(unmappedList, addedList))

            // /* returning  lowest bit no to be added */
            // return res[0]
        } else {
            /* Normal Coil Status/Register( Not Bitmasking) Checking */
            /* If no mapping found then return modbus starting address */
            if (MODBUS_MAPPED_DATA != null) {
                /* Filtering Modbus json object by selected address and getting mapped unique modbus address points */
                mapppedList = sortAscending([
                    ...new Set(
                        getKeyByValue(
                            MODBUS_MAPPED_DATA.filter(
                                x =>
                                    // inputModbusAddr == x.modbus_addr &&
                                    mapid != x.mapid
                            ),
                            'modbus_addr'
                        )
                    ),
                ])
            }

            /* Getting unmappped list of address by generating address range between modbus start address and start address + points i.e. last address*/
            const modbusEndAddress = +modbusData[5] + +modbusData[6] - 1
            unmappedList = sortAscending(
                diffArray(range(+modbusData[5], modbusEndAddress), mapppedList)
            )
        }
    }

    if (check) {
        if (
            !mapppedList.includes(checkValue) &&
            !addedList.includes(checkValue) &&
            unmappedList.includes(checkValue)
        ) {
            return checkValue
        } else {
            console.error('Already mapped or added value')
        }
    }

    /* Getting  bits  array remaining to be added */
    res = sortAscending(diffArray(unmappedList, addedList))

    /* returning first value from array to be added */
    return res[0]
}
function getAnalogHTMLEle(modbusPoint1Addr, iec104Address, id, formId) {
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="65535" value="${modbusPoint1Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" value="${iec104Address}"  class="slider form-control" placeholder="Enter IEC104 Address" style="width: 60px;" required >
    </div>
    <div>
        <button id="deleteBtn_${id}" data-id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}
function getSinglePointHTMLEle(modbusPoint1Addr, iec104Address, id, formId) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)

    const max = bitMaskingAvail
        ? 15
        : 65535 /* If Bit Masking is enabled then maximum available bit length is 16 (0-15) since Modbus Address has 2-byte values*/
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="${max}" value="${modbusPoint1Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" value="${iec104Address}" class="slider form-control" placeholder="Enter IEC104 Address" style="width: 60px;" required >
    </div>
    <div>
        <button id="deleteBtn_${id}" data-id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}
function getDoublePointHTMLEle(
    modbusPoint1Addr,
    modbusPoint2Addr,
    iec104Address,
    id,
    formId
) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)

    const max = bitMaskingAvail
        ? 15
        : 65535 /* If Bit Masking is enabled then maximum available bit length is 16 (0-15) since Modbus Address has 2-byte values*/
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="${max}" value="${modbusPoint1Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p1_${id}" name="modbus_p1_${id}" min="0" max="${max}" value="${modbusPoint2Addr}" class="slider form-control" placeholder="Enter Modbus Address" style="width: 60px;" required >
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" value="${iec104Address}" class="slider form-control" placeholder="Enter IEC104 Address" style="width: 60px;" required >
    </div>
    <div>
        <button id="deleteBtn_${id}" data-id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}
function getColumnDivHTMLElements(id, isDoublePoint = false) {
    const htmlEle = `<div id="addrMapCol_${id}" data-col-id="${id}" style="display: inline-flex;flex-direction: column;padding: 0px 10px;border-right-style: solid;border-right-width: 2px;"> 
        <div style="display:flex;align-items: center;margin: 10px 0px;">
            <span style="width:60px;margin-left: 15px;font-weight: bold;">Modbus Point 0</span>
            ${
                isDoublePoint
                    ? `<span style="width:60px;margin-left: 15px;font-weight: bold;">Modbus Point 1</span>`
                    : ''
            }
            <span style="width:60px;margin-left: 15px;font-weight: bold;">IEC104 Address</span>
        </div>
    </div>`
    return htmlEle
}
function isMappingColumnPresent(formId, colId) {
    return $(`#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${colId}`).length
        ? true
        : false
}
