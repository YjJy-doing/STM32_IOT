<template>
	<view class="wrap">
		<!-- 轮播图 -->
		<swiper class="swiper" indicator-dots="true" autoplay="true" interval="3000" duration="500">
			<swiper-item v-for="(item, index) in swiperImages" :key="index">
				<image :src="item" class="swiper-image" mode="aspectFill"></image>
			</swiper-item>
		</swiper>
	
		<view class="dev-area">
			<view class="dev-cart">
				<view class="">
					<view class="dev-name">温度</view>
					<image class="dev-logo" src="../../static/temp.png" mode=""></image>
				</view>
				<view class="dev-data">{{temp}} ℃</view>
			</view>
			<view class="dev-cart">
				<view class="">
					<view class="dev-name">湿度</view>
					<image class="dev-logo" src="../../static/humi.png" mode=""></image>
				</view>
				<view class="dev-data">{{humidity}} ℃</view>
			</view>
			<view class="dev-cart">
				<view class="">
					<view class="dev-name">门禁</view>
					<image class="dev-logo" src="../../static/lamp.png" mode=""></image>
				</view>
				<switch :checked="servo" @change="onservoSwitch" color="#00aaff"/>
			</view>
			<view class="dev-cart">
				<view class="">
					<view class="dev-name">人数</view>
					<image class="dev-logo" src="../../static/sum.png" mode=""></image>
				</view>
				<view class="dev-data">{{sum}} 人</view>
			</view>
		</view>
	</view>
</template>

<script>
	const {
		createCommonToken
	} = require('@/key.js')
	export default {
		data() {
			return {
				temp: '',
				humidity: '',
				servo: true,
				sum: '',
				token: '',
				swiperImages: [
					'../../static/lunbo-0.jpg', // 轮播图
					'../../static/lunbo-1.jpg', 
					'../../static/lunbo-2.jpg'	
				]
			}
		},
		onLoad() {
			const params = {
				author_key: 'GAAkUiy/5Ero2W4KnRA66aVd+8yVYNe2BfDthEYpLa6DJyG1STlFdTbW1G2UCj+W',
				version: '2022-05-01',
				user_id: '416057',
			}
			this.token = createCommonToken(params);
		},
		onShow() {
			this.fetchDevData();
			setInterval(() => {
				this.fetchDevData();
			}, 3000)
		},
		methods: {
			fetchDevData() {
				uni.request({
					url: 'https://iot-api.heclouds.com/thingmodel/query-device-property', //仅为示例，并非真实接口地址。
					method: 'GET',
					data: {
						product_id: 'E2KH6WDkho',
						device_name: 'test'
					},
					header: {
						'authorization': this.token //自定义请求头信息
					},
					success: (res) => {
						console.log(res.data);
						this.humidity = res.data.data[0].value;
						this.servo = res.data.data[1].value === 'true';
						this.sum = res.data.data[2].value;
						this.temp = res.data.data[3].value;
					}
				});
			},
			onservoSwitch(event) {
				console.log(event.detail.value);
				let value = event.detail.value;
				uni.request({
					url: 'https://iot-api.heclouds.com/thingmodel/set-device-property', //仅为示例，并非真实接口地址。
					method: 'POST',
					data: {
						product_id: 'E2KH6WDkho',
						device_name: 'test',
						params: {
							"servo": value
						}
					},
					header: {
						'authorization': this.token //自定义请求头信息
					},
					success: () => {
						console.log('servo ' + (value ? 'ON' : 'OFF') + ' !');
					}
				});
			}
		}
	}
</script>

<style>
	.wrap {
		padding: 30rpx;
		position: relative; /* 使wrap相对定位 */
		z-index: 1; /* 确保wrap在背景之上 */
		min-height: 100vh; /* 确保wrap至少占满整个视口高度 */
	}

	.swiper {
		height: 300rpx; /* 设置轮播图的高度 */
		margin-bottom: 30rpx; /* 给轮播图和下方内容之间留点间距 */
		border-radius: 20rpx; /* 添加圆角效果 */
		overflow: hidden; /* 确保圆角效果生效 */
	}

	.swiper-image {
		width: 100%; /* 使图片宽度自适应 */
		height: 100%; /* 使图片高度自适应 */
	}

	.dev-area {
		display: flex;
		justify-content: space-between;
		flex-wrap: wrap;
	}

	.dev-cart {
		height: 150rpx;
		width: 320rpx;
		border-radius: 100rpx;
		margin-top: 30rpx;
		display: flex;
		justify-content: space-around;
		align-items: center;
		box-shadow: 0 0 15rpx #ccc;
		background: rgba(255, 255, 255, 0.8); /* 添加半透明背景以增强可读性 */
	}

	.dev-name {
		font-size: 20rpx;
		text-align: center;
		color: #6d6d6d;
	}

	.dev-logo {
		width: 70rpx;
		height: 70rpx;
		margin-top: 10rpx;
	}

	.dev-data {
		font-size: 50rpx;
		color: #6d6d6d;
	}

	/* 添加背景图片样式 */
	.wrap::before {
		content: '';
		position: absolute;
		top: 0;
		left: 0;
		right: 0;
		bottom: 0;
		background-image: url('../../static/beijin.jpg'); /* 替换为你的背景图片路径 */
		background-size: cover; /* 背景图片覆盖整个页面 */
		background-position: center; /* 背景图片居中 */
		background-repeat: no-repeat; /* 不重复背景图片 */
		z-index: -1; /* 确保背景在内容后面 */
	}
</style>
