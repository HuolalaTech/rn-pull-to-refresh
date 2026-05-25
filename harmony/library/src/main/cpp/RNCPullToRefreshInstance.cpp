/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "RNCPullToRefreshInstance.h"
#include "PullContext.h"
#include "PullState.h"
#include "PullUtils.h"
#include "RNOH/CppComponentInstance.h"
#include "RNOH/RNInstance.h"
#include "RNOHCorePackage/ComponentInstances/ScrollViewComponentInstance.h"
#include <glog/logging.h>
#include <arkui/native_node.h>

namespace rnoh {

static void receiveEvent(ArkUI_NodeEvent *event) {
    try {
        auto eventType = OH_ArkUI_NodeEvent_GetEventType(event);
        auto target = static_cast<RNCPullToRefreshInstance *>(OH_ArkUI_NodeEvent_GetUserData(event));

        if (eventType == ArkUI_NodeEventType::NODE_SCROLL_EVENT_ON_SCROLL_STOP) {
            if (target) {
                target->handleScrollStop();
            }
            return;
        }
    } catch (std::exception &e) {
        LOG(ERROR) << e.what();
    }
}

RNCPullToRefreshInstance::RNCPullToRefreshInstance(Context context)
    : BaseFabricPullToRefreshComponentInstance(std::move(context)) {

    m_PullRefreshNode.insertChild(m_headerStackNode, 0);
    m_PullRefreshNode.insertChild(m_listStackNode, 1);
    m_PullRefreshNode.insertChild(m_footerStackNode, 2);
    m_PullRefreshNode.setPullToRefreshComponentNodeDelegate(this);

    ArkUI_NumberValue clipValue[] = {{.u32 = 1}};
    ArkUI_AttributeItem clipItem = {clipValue, sizeof(clipValue) / sizeof(ArkUI_NumberValue)};
    NativeNodeApi::getInstance()->setAttribute(m_headerStackNode.getArkUINodeHandle(), NODE_CLIP, &clipItem);
    m_headerStackNode.setAlign(ARKUI_ALIGNMENT_BOTTOM);
    m_headerStackNode.setAlignment(ARKUI_ALIGNMENT_BOTTOM);

    m_headerStackNode.setHeight(0);

    NativeNodeApi::getInstance()->registerNodeEvent(m_PullRefreshNode.getArkUINodeHandle(), NODE_EVENT_ON_APPEAR,
                                                    NODE_EVENT_ON_APPEAR, this);

    panGesture(m_PullRefreshNode.getArkUINodeHandle());
}

RNCPullToRefreshInstance::~RNCPullToRefreshInstance() {
    if (m_panGesture) {
        auto anyGestureApi = OH_ArkUI_QueryModuleInterfaceByName(ARKUI_NATIVE_GESTURE, "ArkUI_NativeGestureAPI_1");
        auto gestureApi = reinterpret_cast<ArkUI_NativeGestureAPI_1 *>(anyGestureApi);
        if (gestureApi) {
            gestureApi->removeGestureFromNode(m_PullRefreshNode.getArkUINodeHandle(), m_panGesture);
        }
        m_panGesture = nullptr;
    }
    unRegisterScroll();
    if (m_footerInstance) {
        m_footerInstance = nullptr;
    }
    if (m_headerInstance) {
        m_headerInstance = nullptr;
    }
    if (animation) {
        animation = nullptr;
    }
}



void RNCPullToRefreshInstance::unRegisterScroll() {
    
    NativeNodeApi::getInstance()->unregisterNodeEvent(m_PullRefreshNode.getArkUINodeHandle(), NODE_EVENT_ON_APPEAR);
    if (m_footerInstance && m_footerInstance->isAutoLoadMore()) {
        std::vector<ComponentInstance::Shared> child = getChildren();
        for (ComponentInstance::Shared c : child) {
            if (c->getComponentName() == "ScrollView") {
                auto scrollView = std::dynamic_pointer_cast<rnoh::ScrollViewComponentInstance>(c);
                if (scrollView != nullptr) {
                    auto &m_node = scrollView->getLocalRootArkUINode();
                    NativeNodeApi::getInstance()->unregisterNodeEvent(m_node.getArkUINodeHandle(),
                                                                      NODE_SCROLL_EVENT_ON_SCROLL_STOP);
                    NativeNodeApi::getInstance()->removeNodeEventReceiver(m_node.getArkUINodeHandle(), receiveEvent);
                }
            }
        }
    }
}

void RNCPullToRefreshInstance::onAppArea() {
    autoRefresh();
    // 注冊滚动监听 如开启自动加载更多开启注册滚动监听
    if (m_footerInstance && m_footerInstance->isAutoLoadMore()) {
        std::vector<ComponentInstance::Shared> child = getChildren();
        for (ComponentInstance::Shared c : child) {
            if (c->getComponentName() == "ScrollView") {
                auto scrollView = std::dynamic_pointer_cast<rnoh::ScrollViewComponentInstance>(c);
                if (scrollView != nullptr) {
                    auto &node = scrollView->getLocalRootArkUINode();
                    NativeNodeApi::getInstance()->addNodeEventReceiver(node.getArkUINodeHandle(), receiveEvent);
                    NativeNodeApi::getInstance()->registerNodeEvent(node.getArkUINodeHandle(),
                                                                    NODE_SCROLL_EVENT_ON_SCROLL_STOP,
                                                                    NODE_SCROLL_EVENT_ON_SCROLL_STOP, this);
                }
            }
        }
    }
}
void RNCPullToRefreshInstance::onChildInserted(ComponentInstance::Shared const &childComponentInstance,
                                               std::size_t index) {
    CppComponentInstance::onChildInserted(childComponentInstance, index);
    auto componentName = childComponentInstance->getComponentName();
    if (componentName == "FabricRefreshHeader") {
        m_headerInstance = std::dynamic_pointer_cast<rnoh::RNCPullToRefreshHeaderInstance>(childComponentInstance);
        m_headerInstance->setPullToRefreshInterface(this);
        packageHeaderNode.insertChild(childComponentInstance->getLocalRootArkUINode(), 0);
        m_headerStackNode.insertChild(packageHeaderNode, index);
//        ArkUI_NumberValue clipValue[] = {{.u32 = 1}};
//        ArkUI_AttributeItem clipItem = {clipValue, sizeof(clipValue) / sizeof(ArkUI_NumberValue)};
//        NativeNodeApi::getInstance()->setAttribute(m_headerStackNode.getArkUINodeHandle(), NODE_CLIP, &clipItem);

    } else if (componentName == "FabricRefreshFooter") {
//        m_footerInstance = std::dynamic_pointer_cast<rnoh::RNCPullToRefreshFooterInstance>(childComponentInstance);
//        m_footerInstance->setPullToRefreshInterface(this);
//        packageFooterNode.insertChild(childComponentInstance->getLocalRootArkUINode(), 0);
//        packageFooterNode.setPosition({0, 0});
//        m_footerStackNode.insertChild(packageFooterNode, 0);
//        m_footerStackNode.setHeight(0);
//        ArkUI_NumberValue clipValue[] = {{.u32 = 1}};
//        ArkUI_AttributeItem clipItem = {clipValue, sizeof(clipValue) / sizeof(ArkUI_NumberValue)};
//        NativeNodeApi::getInstance()->setAttribute(m_footerStackNode.getArkUINodeHandle(), NODE_CLIP, &clipItem);
    } else {
        // 设置 m_listStackNode 的 clip
        ArkUI_NumberValue clipValue[] = {{.u32 = 1}};
        ArkUI_AttributeItem clipItem = {clipValue, sizeof(clipValue) / sizeof(ArkUI_NumberValue)};
        NativeNodeApi::getInstance()->setAttribute(m_listStackNode.getArkUINodeHandle(), NODE_CLIP, &clipItem);


        // weight 1
        ArkUI_NumberValue weightValue[] = {{.u32 = 1}};
        ArkUI_AttributeItem weightItem = {weightValue, sizeof(weightValue) / sizeof(ArkUI_NumberValue)};
        NativeNodeApi::getInstance()->setAttribute(m_listStackNode.getArkUINodeHandle(), NODE_LAYOUT_WEIGHT, &weightItem);
        
        m_listStackNode.insertChild(childComponentInstance->getLocalRootArkUINode(), index);
    }
}

void RNCPullToRefreshInstance::onChildRemoved(ComponentInstance::Shared const &childComponentInstance) {
    CppComponentInstance::onChildRemoved(childComponentInstance);
    m_PullRefreshNode.removeChild(childComponentInstance->getLocalRootArkUINode());
};

ArkUINode &RNCPullToRefreshInstance::getLocalRootArkUINode() { return m_PullRefreshNode; };


void RNCPullToRefreshInstance::onPropsChanged(SharedConcreteProps const &props) {
    CppComponentInstance::onPropsChanged(props);
};


void RNCPullToRefreshInstance::panGesture(ArkUI_NodeHandle arkUI_NodeHandle) {
    auto anyGestureApi = OH_ArkUI_QueryModuleInterfaceByName(ARKUI_NATIVE_GESTURE, "ArkUI_NativeGestureAPI_1");
    auto gestureApi = reinterpret_cast<ArkUI_NativeGestureAPI_1 *>(anyGestureApi);
    if (!m_panGesture) {
        m_panGesture = gestureApi->createPanGesture(1, GESTURE_DIRECTION_VERTICAL, 0.1);
    }
    auto onPanActionCallBack = [](ArkUI_GestureEvent *event, void *extraParam) {
        if (!event || !extraParam) {
            return;
        }
        RNCPullToRefreshInstance *instance = (RNCPullToRefreshInstance *)(extraParam);
        if (!instance)
            return;

        ArkUI_GestureEventActionType actionType = OH_ArkUI_GestureEvent_GetActionType(event);
        if (actionType == GESTURE_EVENT_ACTION_ACCEPT) {
            instance->offsetY = 0;
            instance->downY = OH_ArkUI_PanGesture_GetOffsetY(event);
            instance->touchYOld = instance->offsetY;
        } else if (actionType == GESTURE_EVENT_ACTION_UPDATE) {
            instance->offsetY = OH_ArkUI_PanGesture_GetOffsetY(event) - instance->downY;
            DLOG(INFO)<<"updatePull:"<<instance->offsetY<< "downY: " << instance->downY;
            if (instance->downY >= 0) { // 下拉
                instance->onActionPullUpdate();
            }
//            else {
//                instance->onActionUpUpdate();
//            }

        } else if (actionType == GESTURE_EVENT_ACTION_END) {
            auto offsetY = OH_ArkUI_PanGesture_GetOffsetY(event) - instance->downY;
            DLOG(INFO)<<"updatePull End:"<<offsetY;
            if (offsetY >= 0) { // 下拉
                instance->onActionPullEnd();
            }
//            else {
//                instance->onActionUpEnd();
//            }
        }
    };
    gestureApi->setGestureEventTarget(
        m_panGesture, GESTURE_EVENT_ACTION_ACCEPT | GESTURE_EVENT_ACTION_UPDATE | GESTURE_EVENT_ACTION_END, this,
        onPanActionCallBack);
    gestureApi->addGestureToNode(arkUI_NodeHandle, m_panGesture, PARALLEL, NORMAL_GESTURE_MASK);
}

void RNCPullToRefreshInstance::onActionPullUpdate() {
    if (state == FREE || state == PULL_DOWN_1 || state == PULL_DOWN_2 || state == PULL_UP) {
        touchYNew = offsetY;
        if (!isComponentTop()) {
            DLOG(INFO)<<"updatePull !isComponentTop"<<trYTop;
            return;
        }
        auto isPullAction = (touchYNew - touchYOld) > 0;
        if (state == FREE || state == PULL_DOWN_1 || state == PULL_DOWN_2) {
            // 获取最新位移距离
            float trY = touchYNew - touchYOld;
            // 计算当前需要位移的距离
            trYTop = this->getTranslateYOfRefresh(trY, SENSITIVITY);
            // 开始下拉时阻止 ScrollView 响应
            DLOG(INFO)<<"updatePull trYTop"<<trYTop << "try: " << trY << "touchYOld: " << touchYOld;

            if (trYTop > 0) {
                blockScrollView(true);
            }
            else{
                blockScrollView(false);
            }
            setPullHeaderHeight(trYTop);
            if(trYTop <= 0){
                state = FREE;
                onStateChanged(true, JS_PullToRefreshStateIdle);
            }
            else if (trYTop  < PullContext::currentHeaderHeight) {
                state = PULL_DOWN_1;
                onStateChanged(true, JS_PullToRefreshStateIdle);
            } else {
                state = PULL_DOWN_2;
                onStateChanged(true, JS_PullToRefreshStateComing);
            }
        }
        touchYOld = touchYNew;
    }
}

void RNCPullToRefreshInstance::onActionPullEnd() {
    // 手势结束，立即恢复 ScrollView 响应
    blockScrollView(false);
    auto maxTranslate = MAX_TRANSLATE;
    if (trYTop > 0 && up_status == Up_FREE) {
        if (state == FREE || state == PULL_DOWN_1 || state == PULL_DOWN_2) {
            if (trYTop  < PullContext::currentHeaderHeight) {
                DLOG(INFO)<<"updatePull End trYTop  < PullContext::currentHeaderHeight"<<trYTop;
                closeHeaderRefresh(0, PULL_HEADER);
            } else {
                toRefresh();
            }
        }
    }
}
void RNCPullToRefreshInstance::onActionUpEnd() {
    // 手势结束，立即恢复 ScrollView 响应
    blockScrollView(false);
    auto maxTranslate = MAX_TRANSLATE;
    if (trYTop > 0 && state == FREE) {
        if (up_status == Up_FREE || up_status == Up_PULL_DOWN_1 || up_status == Up_PULL_DOWN_2) {
            if ((trYTop  < PullContext::currentHeaderHeight) || (m_footerInstance && m_footerInstance->isNoMoreData())) {
                DLOG(INFO)<<"RNCPullToRefreshInstance::onActionUpEnd";
                closeHeaderRefresh(0, PULL_FOOTER);
            } else {
                up_status = Up_REFRESHING;
                // 这个位置要设置高度(原footer高度)，收回去
                if (m_footerInstance) {
                    trYTop = m_footerInstance->getFooterHeight();
                } else {
                    trYTop = PullContext::currentHeaderHeight;
                }

                onStateChanged(false, JS_PullToRefreshStateRefreshing);
                this->onRefresh(false);
                setUpFooterHeight(trYTop);
            }
        }
    }
}

void RNCPullToRefreshInstance::onActionUpUpdate() {
    if (up_status == Up_FREE || up_status == Up_PULL_DOWN_1 || up_status == Up_PULL_DOWN_2 || up_status == Up_PULL_UP) {
        touchYNew = offsetY;
        if (!isComponentBottom()) {
            touchYOld = touchYNew;
            return;
        }
        float trY = touchYOld - touchYNew;
        if ((up_status == Up_FREE && trY > 0) || up_status == Up_PULL_DOWN_1 || up_status == Up_PULL_DOWN_2) {
            float des = this->getTranslateYOfRefresh(trY, 0.3);
            trYTop = des;
            // 开始上拉时阻止 ScrollView 响应
            if (trYTop > 0) {
                blockScrollView(true);
            }
            setUpFooterHeight(trYTop);
            if (trYTop < PullContext::currentHeaderHeight) {
                up_status = Up_PULL_DOWN_1;
            } else {
                up_status = Up_PULL_DOWN_2;
                onStateChanged(false, JS_PullToRefreshStateComing);
            }
        }
        touchYOld = touchYNew;
    }
}


float RNCPullToRefreshInstance::getTranslateYOfRefresh(float newTranslateY, float sensitivity) {
    facebook::react::Float maxTranslateY = MAX_TRANSLATE;
    // 阻尼值计算
    facebook::react::Float dampingFactor;
    if ((trYTop / maxTranslateY) < 0.2) {
        dampingFactor = 0.8;
    } else if ((trYTop / maxTranslateY) < 0.4) {
        dampingFactor = 0.5;
    } else if ((trYTop / maxTranslateY) < 0.6) {
        dampingFactor = 0.3;
    } else if ((trYTop / maxTranslateY) < 0.8) {
        dampingFactor = 0.2;
    } else {
        dampingFactor = 0.05;
    }
    newTranslateY = newTranslateY * dampingFactor * sensitivity;
    // 下拉值计算
    facebook::react::Float newTotalTranslateY = trYTop + newTranslateY;
    DLOG(INFO)<<"updatePull calc: trYTop "<<trYTop << "newTranslateY: " << newTranslateY;

    if (newTotalTranslateY > maxTranslateY) {
        return maxTranslateY;
    } else if (newTotalTranslateY < 0) {
        return 0;
    } else {
        return newTotalTranslateY;
    }
}


void RNCPullToRefreshInstance::setPullHeaderHeight(float height) {
    m_headerStackNode.setHeight(height);
    onOffsetChanged(true, height);
}
void RNCPullToRefreshInstance::setUpFooterHeight(float height) {
    m_footerStackNode.setHeight(height);
    onOffsetChanged(false, height);
}

void RNCPullToRefreshInstance::onNativeResponderBlockChange(bool blocked) {
    std::vector<ComponentInstance::Shared> child = getChildren();
    for (ComponentInstance::Shared c : child) {
        if (c->getComponentName() == "ScrollView") {
            auto scrollView = std::dynamic_pointer_cast<rnoh::ScrollViewComponentInstance>(c);
            if (scrollView != nullptr) {
                scrollView->setNativeResponderBlocked(blocked, "PullToRefresh");
            }
            break;
        }
    }
}

void RNCPullToRefreshInstance::blockScrollView(bool block) {
    if (m_scrollBlocked == block) {
        return; // 状态没变，不重复操作
    }
    m_scrollBlocked = block;
    onNativeResponderBlockChange(block);
}

bool RNCPullToRefreshInstance::isComponentTop() {
    std::vector<ComponentInstance::Shared> child = getChildren();
    for (ComponentInstance::Shared c : child) {
        if (c->getComponentName() == "ScrollView") {
            auto scrollView = std::dynamic_pointer_cast<rnoh::ScrollViewComponentInstance>(c);
            if (scrollView != nullptr) {
                return scrollView->getScrollViewMetrics().contentOffset.y <= 0 && up_status == Up_FREE;
            }
        }
    }
    return false;
};

bool RNCPullToRefreshInstance::isComponentBottom() {
    std::vector<ComponentInstance::Shared> child = getChildren();
    for (ComponentInstance::Shared c : child) {
        if (c->getComponentName() == "ScrollView") {
            auto scrollView = std::dynamic_pointer_cast<rnoh::ScrollViewComponentInstance>(c);
            if (scrollView != nullptr) {
                // 内容高度-可视高度
                auto maxScrollHeight = scrollView->getScrollViewMetrics().contentSize.height -
                                       scrollView->getScrollViewMetrics().containerSize.height;
                return scrollView->getScrollViewMetrics().contentOffset.y >= maxScrollHeight - 10 && state == FREE;
            }
        }
    }
    return false;
};


void RNCPullToRefreshInstance::onRefresh(bool isHeader) {
    if (m_headerInstance && isHeader) {
        m_headerInstance->onRefresh();
    }
    if (m_footerInstance && !isHeader) {
        setListScrollPosition(m_footerInstance->getChildHeight());
        m_footerInstance->onRefresh();
    }
}

/**
 * TODO 因js端定位的内容高度已经定死，导致刷新底部的时候，内容与其底部有重叠，先将内容在y轴上偏移下
 * @param y
 */
void RNCPullToRefreshInstance::setListScrollPosition(float y) {
    std::vector<ComponentInstance::Shared> child = getChildren();
    for (ComponentInstance::Shared c : child) {
        if (c->getComponentName() == "ScrollView") {
            auto scrollView = std::dynamic_pointer_cast<rnoh::ScrollViewComponentInstance>(c);
            if (scrollView != nullptr) {
                scrollView->getLocalRootArkUINode().setPosition({0, -y});
            }
        }
    }
}

void RNCPullToRefreshInstance::onStateChanged(bool isHeader, int status) {
    if (m_headerInstance && isHeader) {
        m_headerInstance->onStateChanged(status);
    }
    if (m_footerInstance && !isHeader) {
        m_footerInstance->onStateChanged(status);
    }
}
void RNCPullToRefreshInstance::onOffsetChanged(bool isHeader, float offset) {
    if (m_headerInstance && isHeader) {
        m_headerInstance->onOffsetChanged(offset);
    }
    if (m_footerInstance && !isHeader) {
        m_footerInstance->onOffsetChanged(offset);
    }
}


// 回弹
void RNCPullToRefreshInstance::toRefresh() {
    float target = PullContext::currentHeaderHeight;
    DLOG(INFO)<<"RNCPullToRefreshInstance::toRefresh";

    if (trYTop == target) {
        DLOG(INFO)<<"pull-to-refresh toRefresh trYTop:"<<trYTop << ";target:"<<target;
        return;
    }
    if (animation != nullptr && (
        animation->GetAnimationStatus() == ANIMATION_START ||
        animation->GetAnimationStatus() == ANIMATION_RUN)
    ) {
        return;
    }
    if (animation == nullptr) {
        animation = std::make_shared<PullAnimated>();
    }
    animation->SetAnimationParams(
        static_cast<std::chrono::milliseconds>(ANIMA_JUMP_REFRESHING), trYTop, target, [this, target](double value) {
            trYTop = value < 0 ? 0 : value;
            auto instance = std::static_pointer_cast<RNInstanceInternal>(m_deps->rnInstance.lock());
            if (!instance) {
                return;
            }
            instance->getTaskExecutor()->runTask(
                TaskThread::MAIN, [wptr = this->weak_from_this(), target, wInstance = instance->weak_from_this()] {
                    auto ptr = std::static_pointer_cast<RNCPullToRefreshInstance>(wptr.lock());
                    if (ptr) {
                        ptr->setPullHeaderHeight(ptr->trYTop);
                        if (ptr->trYTop <= target) {
                            ptr->state = REFRESHING;
                            ptr->trYTop = PullContext::currentHeaderHeight; // 这个位置要设置高度，收回去
                            ptr->onStateChanged(true, JS_PullToRefreshStateRefreshing);
                            ptr->onRefresh(true);
                            ptr->setPullHeaderHeight(ptr->trYTop);
                            ptr->m_PullRefreshNode.markDirty();
                            if (ptr->animation && ptr->animation->GetAnimationStatus() != ANIMATION_FREE) {
                                ptr->animation = nullptr;
                            }
                        }
                    }
                });
        });
    if (animation->GetAnimationStatus() == ANIMATION_FREE || animation->GetAnimationStatus() == ANIMATION_FINISH) {
        animation->Start();
    }
}

void RNCPullToRefreshInstance::closeHeaderRefresh(float target, int closeTag) {
    DLOG(INFO)<<"RNCPullToRefreshInstance::closeHeaderRefresh";

    if (trYTop == target) {
        DLOG(INFO)<<"pull-to-refresh closeHeaderRefresh trYTop:"<<trYTop << ";target:"<<target;
        return;
    }
    if (animation != nullptr && (animation->GetAnimationStatus() == ANIMATION_START ||
                                 animation->GetAnimationStatus() == ANIMATION_RUN)) {
        return;
    }
    if (animation == nullptr) {
        animation = std::make_shared<PullAnimated>();
    }
    animation->SetAnimationParams(
        static_cast<std::chrono::milliseconds>(ANIMA_DURATION), trYTop, target, [this, closeTag](double value) {
            trYTop = value < 0 ? 0 : value;
            auto instance = std::static_pointer_cast<RNInstanceInternal>(m_deps->rnInstance.lock());
            if (!instance) {
                return;
            }
            instance->getTaskExecutor()->runTask(
                TaskThread::MAIN, [wptr = this->weak_from_this(), closeTag, wInstance = instance->weak_from_this()] {
                    auto ptr = std::static_pointer_cast<RNCPullToRefreshInstance>(wptr.lock());
                    if (ptr) {
                        if (closeTag == PULL_HEADER) {
                            ptr->setPullHeaderHeight(ptr->trYTop);
                        }
                        if (closeTag == PULL_FOOTER) {
                            ptr->setUpFooterHeight(ptr->trYTop);
                        }

                        if (ptr->trYTop == 0) {
                            ptr->state = FREE;
                            ptr->up_status = Up_FREE;
                            if (closeTag == PULL_HEADER) {
                                ptr->onStateChanged(true, JS_PullToRefreshStateIdle);
                            }
                            if (closeTag == PULL_FOOTER) {
                                ptr->onStateChanged(false, JS_PullToRefreshStateIdle);
                            }
                            ptr->m_PullRefreshNode.markDirty();
                            if (ptr->animation && ptr->animation->GetAnimationStatus() != ANIMATION_FREE) {
                                ptr->animation = nullptr;
                            }
                        }
                    }
                });
        });
    if (animation->GetAnimationStatus() == ANIMATION_FREE ||
        animation->GetAnimationStatus() == ANIMATION_FINISH) {
        animation->Start();
    }
}

/**
 * 自动下拉刷新
 */
void RNCPullToRefreshInstance::autoRefresh() {
    if (m_headerInstance && m_headerInstance->getRefreshing() && state == FREE) { // 设置自动刷新
        // 模拟下拉操作
        autoAnimation(true);
    }
}

/**
 * 自动上拉刷新
 */
void RNCPullToRefreshInstance::handleScrollStop() {
    if (m_footerInstance && m_footerInstance->isAutoLoadMore() && up_status == Up_FREE &&
        !(m_footerInstance->isNoMoreData()) && isComponentBottom()) {
        // 模拟上拉操作
        autoAnimation(false);
    }
}
void RNCPullToRefreshInstance::autoAnimation(bool isHeader) {
    DLOG(INFO)<<"RNCPullToRefreshInstance::autoAnimation";
    if (animation != nullptr && (animation->GetAnimationStatus() == ANIMATION_START ||
                                 animation->GetAnimationStatus() == ANIMATION_RUN)) {
        return;
    }
    if (animation == nullptr) {
        animation = std::make_shared<PullAnimated>();
    }
    animation->SetAnimationParams(
        static_cast<std::chrono::milliseconds>(ANIMA_DURATION), 0, MAX_TRANSLATE / 2, [this, isHeader](double value) {
            trYTop = value < 0 ? 0 : value;
            auto instance = std::static_pointer_cast<RNInstanceInternal>(m_deps->rnInstance.lock());
            if (!instance) {
                return;
            }
            instance->getTaskExecutor()->runTask(
                TaskThread::MAIN, [wptr = this->weak_from_this(), isHeader, wInstance = instance->weak_from_this()] {
                    auto ptr = std::static_pointer_cast<RNCPullToRefreshInstance>(wptr.lock());
                    if (ptr) {
                        if (isHeader) {
                            ptr->setPullHeaderHeight(ptr->trYTop);
                        } else {
                            ptr->setUpFooterHeight(ptr->trYTop);
                        }

                        if (ptr->trYTop == MAX_TRANSLATE / 2) {
                            if (isHeader) {
                                ptr->onActionPullEnd();
                            } else {
                                ptr->onActionUpEnd();
                            }
                            ptr->m_PullRefreshNode.markDirty();
                            if (ptr->animation && ptr->animation->GetAnimationStatus() != ANIMATION_FREE) {
                                ptr->animation = nullptr;
                            }
                        }
                    }
                });
        });
    if (animation->GetAnimationStatus() == ANIMATION_FREE ||
        animation->GetAnimationStatus() == ANIMATION_FINISH) {
        animation->Start();
    }
}

void RNCPullToRefreshInstance::onClosePull(int tag) {
    DLOG(INFO)<<"RNCPullToRefreshInstance::onClosePull";

    closeHeaderRefresh(0, tag);
    if (tag == PULL_FOOTER) { // 关闭底部刷新的时候，将内容区域Y轴上的偏移量回归正常
        setListScrollPosition(0);
    }
}
} // namespace rnoh
