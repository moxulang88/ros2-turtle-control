from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

def generate_launch_description():
    # 1. 声明所有可配置参数
    arg_publish_freq = DeclareLaunchArgument(
        'publish_freq',
        default_value='10.0',
        description='速度指令发布频率，单位Hz'
    )

    arg_linear_v = DeclareLaunchArgument(
        'linear_v',
        default_value='1.0',
        description='海龟线速度，单位m/s'
    )

    arg_angular_v = DeclareLaunchArgument(
        'angular_v',
        default_value='1.0',
        description='海龟角速度，单位rad/s'
    )

    arg_use_rviz = DeclareLaunchArgument(
        'use_rviz',
        default_value='false',
        description='是否随启动打开rviz2，可选 true/false'
    )

    # 读取参数值
    publish_freq = LaunchConfiguration('publish_freq')
    linear_v = LaunchConfiguration('linear_v')
    angular_v = LaunchConfiguration('angular_v')
    use_rviz = LaunchConfiguration('use_rviz')

    # 2. 启动海龟仿真器节点
    turtlesim_node = Node(
        package='turtlesim',
        executable='turtlesim_node',
        name='turtlesim'
    )

    # 3. 启动画圆控制节点，透传参数
    turtle_circle_node = Node(
        package='turtle_control',
        executable='turtle_circle',
        name='turtle_circle_node',
        parameters=[
            {'publish_freq': publish_freq},
            {'linear_v': linear_v},
            {'angular_v': angular_v}
        ]
    )

    # 4. 启动位姿订阅节点
    turtle_pose_node = Node(
        package='turtle_control',
        executable='turtle_pose_sub',
        name='turtle_pose_sub_node'
    )

    # 5. 条件启动rviz2：use_rviz为true时才启动
    rviz2_node = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        condition=IfCondition(use_rviz)
    )

    return LaunchDescription([
        arg_publish_freq,
        arg_linear_v,
        arg_angular_v,
        arg_use_rviz,
        turtlesim_node,
        turtle_circle_node,
        turtle_pose_node,
        rviz2_node
    ])
