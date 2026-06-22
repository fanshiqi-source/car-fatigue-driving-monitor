// // index.js
// // 获取应用实例
// const app = getApp()

// Page({
//   data: {
//     //需要修改的地方
//     uid:"9ee011a0ef2e3c779014188041181471",//用户密钥，巴法云控制台获取
//     chargetopic:"car",//传输温湿度的主题，创客云控制台创建
//     device_status:"离线",// 显示led是否在线的字符串，默认离线
//     chargeshow:"未连接",
//     //chargestate:"",//充电枪状态，默认为空
//     money:"",//余额，默认为空
//     power:"", //功率，
//     energy:"",//消耗电量
//     voltage:"",//电压
//     current:"",//电流
//     xinlv:"",//心率
//     temp:"",
//     humidity:"",
//     steps:"",
//     perstat:"",//驾驶状态
//     baojing:"",//报警状态
//     l9stat:"",//震动状态
//     chargeicon:"/utils/img/disconnect.png",//充电枪默认是断开
//     dataTime:"", //记录数据上传的时间
//     client: null,//mqtt客户端，默认为空
//   },

// //屏幕打开时执行的函数
//   onLoad() {
//     //检查设备是否在线
//     this.getOnline()
//     //获取服务器上现在存储的dht11数据
//     this.getcharge()
//     //设置定时器，每3秒请求一下设备状态
//     setInterval(this.getcharge,1000)
//     setInterval(this.getOnline,1000)
//   },

//   //请求设备状态,检查设备是否在线
//   getOnline(){
//     var that = this
//      //api 接口详细说明见巴法云接入文档
//     wx.request({
//       url: 'https://api.bemfa.com/api/device/v1/status/?', //状态api接口，详见巴法云接入文档
//       data: {
//         uid: that.data.uid,
//         topic: that.data.chargetopic,
//       },
//       header: {
//         'content-type': "application/x-www-form-urlencoded"
//       },
//       success (res) {
//         console.log(res.data)
//         if(res.data.status == "online"){//如果在线
//           that.setData({
//             device_status:"在线"  //设置状态为在线
//           })
//         }else{                          //如果不在线
//           that.setData({
//             device_status:"离线",   //设置状态为离线
        
//           })
//         }
//         console.log(that.data.device_status)
//       }
//     })    
//   },

//   getcharge(){
//     //api 接口详细说明见巴法云接入文档
//     var that = this
//     wx.request({
//       url: 'https://api.bemfa.com/api/device/v1/data/1/get/', //状态api接口，详见巴法云接入文档
//       data: {
//         uid: that.data.uid,
//         topic: that.data.chargetopic,
//         num:1
//       },
//       header: {
//         'content-type': "application/x-www-form-urlencoded"
//       },
//       success (res) {
//         console.log(res)
//         if(res.data.msg.indexOf("#") != -1){//如果数据里包含#号，表示获取的是传感器值，因为单片机上传数据的时候用#号进行了包裹
//           //如果有#号就进行字符串分割
//           var all_data_arr = res.data.msg.split("#"); //分割数据，并把分割后的数据放到数组里。
//           console.log(all_data_arr)//打印数组
//           if(all_data_arr[1]==0)
//           that.setData({ //数据赋值给变量
//             perstat:all_data_arr[1],
//             baojing:all_data_arr[2],
//             l9stat:all_data_arr[3],
//             temp:all_data_arr[4],
//             // chargestate:all_data_arr[1],    //
//             // xinlv:all_data_arr[1],          //
//             // steps:all_data_arr[2],
//             // temp:all_data_arr[3],
//             // humidity:all_data_arr[4],
//            // power:all_data_arr[3],
//            // energy:all_data_arr[4]*all_data_arr[3]/60,
//             dataTime:res.data.time
//           })
      
//           if(all_data_arr[1]==0)
//           {
//             that.setData({
//               perstat:"正常"  //设置状态为在线
//             })  
//           }
//           else if(all_data_arr[1]==1)
//           {
//             that.setData({
//               perstat:"疲劳驾驶"  //设置状态为在线
//             })     
//           }

//           if(all_data_arr[2]==0)
//           {
//               that.setData({
//                 baojing:"未报警"
//                 })
//           }
//           else if (all_data_arr[2]==1)
//           {
//               that.setData({
//                 baojing:"已报警"
//                 })
//           }

//           if(all_data_arr[3]==0)
//           {
//               that.setData({
//                 l9stat:"未震动"
//                 })
//           }
//           else if (all_data_arr[3]==1)
//           {
//               that.setData({
//                 l9stat:"震动中"
//                 })
//           }

//         }
//       }
//     })    
//   },
//   //发送开关数据
//   LedSendMsg(msg){
//     wx.request({
//       url: 'https://api.bemfa.com/api/device/v1/data/1/push/get/?', //状态api接口，详见巴法云接入文档
//       data: {
//         uid: this.data.uid,
//         topic: this.data.ledtopic,
//         msg:msg
//       },
//       header: {
//         'content-type': "application/x-www-form-urlencoded"
//       },
//       success (res) {
//       }
//     })   
//   },

// })

// index.js
// 获取应用实例
const app = getApp()

Page({
  data: {
    uid: "451a7be4d10e4f0ca7ccc1e0ff8b666d", // 用户密钥
    chargetopic: "car", // 传输主题
    device_status: "离线",
    chargeshow: "未连接",
    money: "",
    power: "",
    energy: "",
    voltage: "",
    current: "",
    xinlv: "",
    temp: "",
    humidity: "",
    steps: "",
    perstat: "", // 驾驶状态
    baojing: "", // 报警状态
    l9stat: "", // 震动状态
    chargeicon: "/utils/img/disconnect.png",
    dataTime: "",
    client: null,
    lastVibrateTime: 0, // 记录上次震动时间，避免频繁震动
    isVibrating: false, // 新增：标记是否正在震动中，避免重复触发
  },

  onLoad() {
    this.getOnline()
    this.getcharge()
    setInterval(this.getcharge, 1000)
    setInterval(this.getOnline, 1000)
  },

  getOnline() {
    var that = this
    wx.request({
      url: 'https://api.bemfa.com/api/device/v1/status/?',
      data: {
        uid: that.data.uid,
        topic: that.data.chargetopic,
      },
      header: {
        'content-type': "application/x-www-form-urlencoded"
      },
      success(res) {
        that.setData({
          device_status: res.data.status === "online" ? "在线" : "离线"
        })
      }
    })
  },

  getcharge() {
    var that = this
    wx.request({
      url: 'https://api.bemfa.com/api/device/v1/data/1/get/',
      data: {
        uid: that.data.uid,
        topic: that.data.chargetopic,
        num: 1
      },
      header: {
        'content-type': "application/x-www-form-urlencoded"
      },
      success(res) {
        if (res.data.msg.indexOf("#") !== -1) {
          var all_data_arr = res.data.msg.split("#");
          console.log(all_data_arr)

          // 驾驶状态判断
          let perstatText = "正常"
          if (all_data_arr[1] == 1) {
            perstatText = "疲劳驾驶"
            // 震动逻辑：检测到疲劳驾驶且不在震动中，触发5秒震动
            const now = Date.now()
            if (now - that.data.lastVibrateTime > 10000 && !that.data.isVibrating) {
              that.setData({ isVibrating: true }) // 标记正在震动
              that.vibrateFor5Seconds() // 调用5秒震动函数
              that.setData({ lastVibrateTime: now })
            }
          }

          // 报警状态判断
          let baojingText = all_data_arr[2] == 0 ? "未报警" : "已报警"
          // 震动状态判断
          let l9statText = all_data_arr[3] == 0 ? "未震动" : "震动中"

          // 更新页面数据
          that.setData({
            perstat: perstatText,
            baojing: baojingText,
            l9stat: l9statText,
            temp: all_data_arr[4],
            dataTime: res.data.time
          })
        }
      }
    })
  },

  // 新增：持续5秒的震动函数（通过循环短震动实现）
  vibrateFor5Seconds() {
    const that = this
    const totalDuration = 5000 // 总震动时长5000ms
    const interval = 100 // 每100ms触发一次短震动（密集触发增强强度）
    let elapsed = 0 // 已震动时长

    // 定义震动循环函数
    const vibrateLoop = () => {
      // 如果已达到总时长，停止震动
      if (elapsed >= totalDuration) {
        that.setData({ isVibrating: false })
        return
      }
      // 触发一次短震动（15ms）
      wx.vibrateShort()
      // 累加已用时间，继续循环
      elapsed += interval
      setTimeout(vibrateLoop, interval)
    }

    // 启动震动循环
    vibrateLoop()
    console.log("开始5秒震动提醒")
  },

  LedSendMsg(msg) {
    wx.request({
      url: 'https://api.bemfa.com/api/device/v1/data/1/push/get/?',
      data: {
        uid: this.data.uid,
        topic: this.data.ledtopic,
        msg: msg
      },
      header: {
        'content-type': "application/x-www-form-urlencoded"
      },
      success(res) { }
    })
  },

})
