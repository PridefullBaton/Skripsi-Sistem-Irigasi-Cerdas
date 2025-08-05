#pragma once
#include <cstdarg>
namespace Eloquent {
    namespace ML {
        namespace Port {
            class DecisionTree {
                public:
                    /**
                    * Predict class for features vector
                    */
                    int predict(float *x) {
                        if (x[1] <= 0.3574712723493576) {
                            if (x[1] <= 0.24080459773540497) {
                                if (x[0] <= 0.0047846888191998005) {
                                    return 1;
                                }

                                else {
                                    return 0;
                                }
                            }

                            else {
                                if (x[2] <= 0.03815260902047157) {
                                    if (x[4] <= 0.5) {
                                        return 0;
                                    }

                                    else {
                                        if (x[2] <= 0.01606425642967224) {
                                            return 0;
                                        }

                                        else {
                                            return 1;
                                        }
                                    }
                                }

                                else {
                                    if (x[9] <= 0.5) {
                                        if (x[11] <= 0.5) {
                                            if (x[5] <= 0.5) {
                                                if (x[10] <= 0.5) {
                                                    if (x[0] <= 0.2751196101307869) {
                                                        return 1;
                                                    }

                                                    else {
                                                        if (x[0] <= 0.37081338465213776) {
                                                            if (x[1] <= 0.2931034564971924) {
                                                                return 0;
                                                            }

                                                            else {
                                                                return 1;
                                                            }
                                                        }

                                                        else {
                                                            return 1;
                                                        }
                                                    }
                                                }

                                                else {
                                                    return 0;
                                                }
                                            }

                                            else {
                                                return 0;
                                            }
                                        }

                                        else {
                                            return 0;
                                        }
                                    }

                                    else {
                                        return 0;
                                    }
                                }
                            }
                        }

                        else {
                            if (x[1] <= 0.45402298867702484) {
                                if (x[0] <= 0.4497607797384262) {
                                    if (x[5] <= 0.5) {
                                        if (x[8] <= 0.5) {
                                            if (x[11] <= 0.5) {
                                                return 1;
                                            }

                                            else {
                                                if (x[1] <= 0.3689655214548111) {
                                                    return 1;
                                                }

                                                else {
                                                    return 0;
                                                }
                                            }
                                        }

                                        else {
                                            if (x[0] <= 0.10287081450223923) {
                                                return 1;
                                            }

                                            else {
                                                return 0;
                                            }
                                        }
                                    }

                                    else {
                                        return 0;
                                    }
                                }

                                else {
                                    return 0;
                                }
                            }

                            else {
                                if (x[11] <= 0.5) {
                                    if (x[4] <= 0.5) {
                                        return 1;
                                    }

                                    else {
                                        if (x[0] <= 0.5358851850032806) {
                                            return 1;
                                        }

                                        else {
                                            return 0;
                                        }
                                    }
                                }

                                else {
                                    if (x[0] <= 0.09808612614870071) {
                                        return 0;
                                    }

                                    else {
                                        if (x[1] <= 0.6436781585216522) {
                                            if (x[2] <= 0.060240961611270905) {
                                                return 0;
                                            }

                                            else {
                                                if (x[0] <= 0.5334928333759308) {
                                                    return 1;
                                                }

                                                else {
                                                    return 0;
                                                }
                                            }
                                        }

                                        else {
                                            if (x[3] <= 0.0337837846018374) {
                                                return 0;
                                            }

                                            else {
                                                if (x[0] <= 0.6674641072750092) {
                                                    return 1;
                                                }

                                                else {
                                                    return 0;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    /**
                    * Predict readable class name
                    */
                    const char* predictLabel(float *x) {
                        return idxToLabel(predict(x));
                    }

                    /**
                    * Convert class idx to readable name
                    */
                    const char* idxToLabel(uint8_t classIdx) {
                        switch (classIdx) {
                            case 0:
                            return "TIDAK_SIRAM";
                            case 1:
                            return "SIRAM";
                            default:
                            return "Houston we have a problem";
                        }
                    }

                protected:
                };
            }
        }
    }